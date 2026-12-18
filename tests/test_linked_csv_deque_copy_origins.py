import copy
from pathlib import Path
import struct
import sys
import tomllib
import unittest
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'scripts'))
import linked_csv_deque_copy_origins as g
from workflow_manifest import load_manifest

class CsvDequeCopyTests(unittest.TestCase):
    def setUp(self):
        self.spec=tomllib.loads(g.ANCHORS.read_text())
        self.unit=load_manifest()['units'][g.UNIT]
        self.selected=[dict(address=a,size=str(n)) for a,n,_ in g.CONTRACT]
        self.sha=self.spec['target_sha256']
    def check(self,spec=None,unit=None,selected=None,sha=None):
        return g.validate_spec(spec or self.spec,selected or self.selected,unit or self.unit,sha or self.sha)
    def test_valid(self):self.assertEqual(len(self.check()),2)
    def test_target_and_selection_rejected(self):
        with self.assertRaises(ValueError):self.check(sha='0'*64)
        with self.assertRaises(ValueError):self.check(selected=self.selected[:1])
        with self.assertRaises(ValueError):self.check(selected=[self.selected[0],self.selected[0]])
    def test_extent_and_hash_rejected(self):
        for k,v in [('address','0x00411280'),('size',111),('sha256','0'*64)]:
            s=copy.deepcopy(self.spec);s['anchors'][0][k]=v
            with self.assertRaises(ValueError):self.check(spec=s)
    def test_wrong_context_rejected(self):
        for k,v in [('source','src/ui/scene/SceneRenderClusterRuntime.cpp'),('enable_gs',False),('link_runtime','import'),('link_png_sdk',False)]:
            u=copy.deepcopy(self.unit);u[k]=v
            with self.assertRaises(ValueError):self.check(unit=u)
    def test_source_parent_checks_order_not_offsets(self):
        parent=0x1000
        helpers=[0x2000+i*0x10 for i in range(6)]

        def body(order, padding):
            raw=bytearray()
            for index in order:
                raw.extend(b'\x90'*padding)
                raw.extend(b'\xe8'+struct.pack('<i',helpers[index]-parent-len(raw)-5))
            return bytes(raw)+b'\xc3'

        self.assertEqual(g.source_parent_edges(body([2,1,0],0),parent,helpers),[0,5,10])
        self.assertEqual(g.source_parent_edges(body([2,1,0],2),parent,helpers),[2,9,16])
        for order in ([2,0,1],[2,1],[2,1,0,3]):
            with self.assertRaisesRegex(ValueError,'caller edges differ'):
                g.source_parent_edges(body(order,0),parent,helpers)

if __name__=='__main__':unittest.main()
