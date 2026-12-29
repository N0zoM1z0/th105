"""Synthetic x86 MSVC declarations for the linker-binding ABI audit."""
import importlib.util
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import link_alias_abi as abi


def fn(text, symbol="?f"):
    return abi.parse_demangled(symbol, text)


def codes(findings, severity=None):
    return {f.code for f in findings if severity is None or f.severity == severity}


class LinkAliasAbiTests(unittest.TestCase):
    def test_identical_and_register_compatible_bindings_are_clean(self):
        same = fn("public: void __thiscall A::f(int, float)")
        self.assertEqual(abi.compare_calls(same, fn("public: void __thiscall B::g(int, float)")), [])
        # A no-argument member runs a fastcall body that takes its object in ECX.
        view = fn("public: void __thiscall A::f(void)")
        owner = fn("void __fastcall g(struct B *)")
        self.assertEqual(codes(abi.compare_calls(view, owner), "error"), set())

    def test_stack_cleanup_and_missing_register_are_errors(self):
        self.assertIn("stack-cleanup", codes(abi.compare_calls(
            fn("void __cdecl f(int)"), fn("void __stdcall g(int)")), "error"))
        self.assertIn("missing-arg", codes(abi.compare_calls(
            fn("public: void __thiscall A::f(int)"), fn("void __fastcall g(struct A *, int)")), "error"))
        self.assertIn("missing-arg", codes(abi.compare_calls(
            fn("void __cdecl f(int)"), fn("void __cdecl g(int, int)")), "error"))

    def test_result_location_mismatches(self):
        self.assertIn("x87-leak", codes(abi.compare_calls(
            fn("void __cdecl f(void)"), fn("float __cdecl g(void)")), "error"))
        self.assertIn("void-result", codes(abi.compare_calls(
            fn("int __cdecl f(void)"), fn("void __cdecl g(void)")), "error"))
        self.assertIn("result-kind", codes(abi.compare_calls(
            fn("int __cdecl f(void)"), fn("float __cdecl g(void)")), "error"))
        self.assertIn("narrow-result", codes(abi.compare_calls(
            fn("int __cdecl f(void)"), fn("bool __cdecl g(void)")), "warn"))
        self.assertIn("narrow-arg", codes(abi.compare_calls(
            fn("void __cdecl f(bool)"), fn("void __cdecl g(int)")), "warn"))
        self.assertIn("arg-kind", codes(abi.compare_calls(
            fn("void __cdecl f(int)"), fn("void __cdecl g(float)")), "error"))

    def test_hidden_aggregate_result_matches_an_explicit_out_pointer(self):
        view = fn("public: unsigned int * __thiscall A::f(unsigned int *, char const *)")
        owner = fn("public: struct R __thiscall B::g(char const *)")
        self.assertEqual(codes(abi.compare_calls(view, owner, lambda t: True), "error"), set())
        # A register-returned aggregate has no hidden pointer: the views disagree.
        self.assertTrue(codes(abi.compare_calls(view, owner, lambda t: False), "error"))

    def test_c_declarations_drop_parameter_names(self):
        decl = abi.parse_c_declaration(
            "f", 'unsigned char __cdecl f(const void *source, unsigned int size, unsigned index)')
        self.assertEqual([(p.kind, p.size) for p in decl.params], [("ptr", 4), ("int", 4), ("int", 4)])
        self.assertEqual((decl.result.kind, decl.result.size), ("int", 1))
        self.assertEqual(abi.decorated_c_name("@g@8"), ("g", "__fastcall", 8))
        self.assertEqual(abi.decorated_c_name("_h@4"), ("h", "__stdcall", 4))

    def test_data_views(self):
        array = abi.parse_c_declaration("a", "const int a[]")
        bounded = abi.parse_c_declaration("a", "const int a[16]")
        self.assertEqual(abi.compare_data(array, bounded), [])
        word = abi.parse_c_declaration("w", "short w")
        dword = abi.parse_c_declaration("w", "int w")
        self.assertIn("data-type", codes(abi.compare_data(word, dword), "error"))


class UnitRelocationAddressTests(unittest.TestCase):
    ROOT = Path(__file__).resolve().parents[1]

    def test_short_unit_keys_resolve_per_unit(self):
        symbol = "?sample@FontView@@QAEHXZ"
        unrelated = "?sample@NoSuchView@@QAEHXZ"
        compare = abi._compare_module(self.ROOT)
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "config").mkdir()
            (root / "font.cpp").write_text("struct FontView {};\n")
            (root / "other.cpp").write_text("struct OtherView {};\n")
            (root / "config" / "match-units.toml").write_text('''
[units.qualified]
[[units.qualified.functions]]
rel32_targets = ["FontView_sample=0x401000"]
[units.bare]
source = "font.cpp"
[[units.bare.functions]]
rel32_targets = ["sample=0x401100"]
[units.unrelated]
source = "other.cpp"
[[units.unrelated.functions]]
rel32_targets = ["sample=0x401200"]
''')
            with patch.object(abi, "_compare_module", return_value=compare):
                hits = abi.unit_relocation_addresses(root, {symbol, unrelated})
        self.assertEqual(dict(hits[symbol]), {0x401000: ["qualified"], 0x401100: ["bare"]})
        self.assertNotIn(unrelated, hits)


@unittest.skipUnless(abi.find_undname(), "llvm-undname is not installed")
class LinkAliasAuditSmoke(unittest.TestCase):
    def test_a_wrong_binding_fails_the_audit(self):
        path = Path(__file__).resolve().parents[1] / "scripts" / "audit-link-aliases.py"
        spec = importlib.util.spec_from_file_location("audit_link_aliases", path)
        audit = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(audit)
        bad = [("?update_shared_state@Youmu@@UAEXXZ", "?selector_random_range@th105@@YGHHH@Z")]
        rows, _ = audit.audit(bad, [], abi.find_undname())
        self.assertTrue({"stack-cleanup", "missing-arg"} & codes(rows[0]["findings"], "error"))


if __name__ == "__main__":
    unittest.main()
