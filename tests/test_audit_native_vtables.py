"""Name pairing and equivalence helpers of the native vtable audit."""
import importlib.util
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
spec = importlib.util.spec_from_file_location("audit_native_vtables", ROOT / "scripts" / "audit-native-vtables.py")
vt = importlib.util.module_from_spec(spec)
spec.loader.exec_module(vt)


class FakeCode(vt.Code):
    """Code over fixed instruction lists instead of a PE image."""

    def __init__(self, bodies, names):
        self.bodies, self.by_address, self.demangled = bodies, names, {}

    def body(self, start):
        return self.bodies[start]


class NativeVtableAuditTests(unittest.TestCase):
    def test_rtti_names_pair_across_namespace_tag_and_rename(self):
        self.assertEqual(vt.normalize(".?AVCMenuResult@th105@@"), vt.normalize(".?AVCMenuResult@@"))
        self.assertEqual(vt.normalize(".?AUBG02@th105@@"), vt.normalize(".?AVBG02@@"))
        self.assertEqual(vt.normalize(".?AVCDPP_INPUT@@"), vt.normalize(".?AVCDPP_INPUT@th105@@"))
        self.assertNotEqual(vt.normalize(".?AVCSelectSV@@"), vt.normalize(".?AVCSelectCL@@"))

    def test_same_ignores_eh_data_but_not_a_different_callee(self):
        names = {0x10: ["__ehhandler$?a"], 0x20: ["__ehhandler$?b"], 0x30: ["?x"], 0x40: ["?y"]}
        code = FakeCode({1: ["push 0x000010", "call 0x000030", "ret "],
                         2: ["push 0x000020", "call 0x000030", "ret "],
                         3: ["push 0x000020", "call 0x000040", "ret "]}, names)
        self.assertTrue(code.same(1, 2))
        self.assertFalse(code.same(2, 3))

    def test_forwarder_must_only_reach_the_expected_body(self):
        code = FakeCode({1: ["add ecx, -0x6dc", "jmp 0x401000"],
                         2: ["call 0x401000", "call 0x402000", "ret "]}, {})
        self.assertTrue(code.forwards(1, {0x401000}))
        self.assertFalse(code.forwards(2, {0x401000}))

    def test_source_stems_follow_cpp_includes(self):
        stems = vt.source_stems(ROOT / "src" / "ui" / "profile" / "ProfileUiInfrastructure.cpp")
        self.assertIn("ProfileUiMenuPresentation", stems)


if __name__ == "__main__":
    unittest.main()
