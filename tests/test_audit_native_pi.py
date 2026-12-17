"""Shared-storage and reach checks of the native PI audit on synthetic layouts."""
import bisect
import importlib.util
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
spec = importlib.util.spec_from_file_location("audit_native_pi", ROOT / "scripts" / "audit-native-pi.py")
pi = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pi)


class FakeImage:
    """Writable data symbols at native addresses, in map section 3."""

    def __init__(self, symbols):
        self.address = dict(symbols)
        self.section = {name: 3 for name in symbols}
        self.data_starts = sorted(self.address.values())

    def extent(self, address):
        i = bisect.bisect_right(self.data_starts, address)
        return self.data_starts[i] - address if i < len(self.data_starts) else 1 << 20


def row(symbol, addend_text):
    return {"coff_symbol": symbol, "addends": addend_text}


class NativePiTests(unittest.TestCase):
    def test_addends_are_signed(self):
        self.assertEqual(pi.addends("0;4;0xFFFFFFFC;0x630"), [0, 4, -4, 0x630])

    def test_a_member_split_into_its_own_global_is_reported(self):
        image = FakeImage({"owner": 0x1000, "member": 0x2000})
        retail = {"owner": {0x6FC598}, "member": {0x6FC5FC}}
        findings = pi.shared_storage(image, retail, [row("owner", "0;0x64")])
        self.assertEqual(len(findings), 1)
        self.assertIn("member is owner+0x64", findings[0])

    def test_a_member_kept_at_its_offset_or_outside_the_extent_is_clean(self):
        image = FakeImage({"owner": 0x1000, "member": 0x1064, "neighbour": 0x5000})
        retail = {"owner": {0x6FC598}, "member": {0x6FC5FC}, "neighbour": {0x6FC600}}
        self.assertEqual(pi.shared_storage(image, retail, [row("owner", "0;0x64")]), [])

    def test_one_target_address_on_two_native_objects_is_a_split(self):
        image = FakeImage({"a": 0x1000, "b": 0x2000})
        findings = pi.shared_storage(image, {"a": {0x700000}, "b": {0x700000}}, [])
        self.assertTrue(any("split" in f for f in findings))

    def test_reach_past_the_native_object_is_reported(self):
        image = FakeImage({"table": 0x1000, "next": 0x1010})
        self.assertEqual(pi.reach_check(image, [row("table", "0;0xC")]), [])
        self.assertEqual(len(pi.reach_check(image, [row("table", "0;0x10")])), 1)
        self.assertEqual(len(pi.reach_check(image, [row("table", "0xFFFFFFFC")])), 1)


if __name__ == "__main__":
    unittest.main()
