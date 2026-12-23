"""Small parser and evidence checks. The normal engine map has no parser dependency."""

from collections import Counter
from hashlib import sha256
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
try:
    import tree_sitter
    import tree_sitter_cpp
except ImportError:
    tree_sitter = None
else:
    import function_map as fm


@unittest.skipUnless(tree_sitter, "Optional function map parser unavailable")
class FunctionMap(unittest.TestCase):
    def scan(self, code, links=(), example=None, reports=None):
        self.stats = Counter()
        return [dict(zip(fm.COLUMNS, row)) for row in fm.inventory(
            fm.Parser(fm.LANGUAGE), "tu/a.cpp", code, links, example, reports or {}, self.stats)]

    def test_exclude_calls_declarations_data_and_comments(self):
        code = b"""// int fake() {}
int b();
int data = b();
struct A { int f() { return b(); } };
int f(int x) { return x; }
int f(double) { return 2; }
A &A::self() { return *this; }
"""
        rows = self.scan(code, [(2, "b", "decl"), (5, "return", "note")],
                         dict(kind="function", line="6", symbol="f"))
        self.assertEqual([r["symbol"] for r in rows], ["f", "f", "f", "A::self"])
        self.assertEqual([r["pages"] for r in rows], ["", "note", "", ""])
        self.assertEqual([r["example"] for r in rows], [0, 0, 1, 0])

    def test_guarded_signature_and_split_call(self):
        code = b"""#if defined(_XBOX) && !defined(__clang__)
int old()
#else
int PHYS_CALL current()
#endif
{
#if !defined(_XBOX) || defined(__clang__)
  return compute(1,
#else
  return compute(2,
#endif
      3);
}
"""
        self.assertEqual(len(fm.pc_source(code)), len(code))
        row, = self.scan(code, [(10, "compute", "inactive"), (8, "compute", "active")])
        self.assertEqual((row["line"], row["end"], row["symbol"], row["pages"]), (4, 13, "current", "active"))

    def test_unknown_and_nested_guards(self):
        code = b"#if CUSTOM\n#if defined(__clang__)\nint a() {}\n#else\nint b() {}\n#endif\n#endif"
        self.assertEqual(fm.pc_source(code).count(b"\n"), code.count(b"\n"))
        self.assertIn(b"#if CUSTOM", fm.pc_source(code))
        self.assertEqual([r["symbol"] for r in self.scan(code)], ["a"])

    def test_profiles_require_source_and_distinguish_uncalled(self):
        code = b'extern "C" int run()\n{\n    return 1;\n}'
        digest = sha256(code).hexdigest()
        with tempfile.TemporaryDirectory() as directory:
            file = Path(directory) / "profile.tsv"
            header = "fixture\tpath\tline\tsymbol\tcalls\tbody_sha256\n"
            row = "test\ttu/a.cpp\t1\trun\t{}\t" + digest + "\n"
            file.write_text(header + row.format(0))
            reports = fm.profiles([file])["tu/a.cpp"]
            result, = self.scan(code, reports=reports)
            self.assertEqual((result["profiled"], result["entered"]), (1, ""))
            file.write_text(header + row.format(3))
            reports = fm.profiles([file, file])["tu/a.cpp"]
            self.scan(code, reports=reports)
            self.assertEqual(self.stats["entered"], 1)
            for change in (b"\n" + code, code.replace(b"1", b"2"), code.replace(b"run", b"test")):
                with self.subTest(change=change), self.assertRaisesRegex(ValueError, "unmatched"):
                    self.scan(change, reports=reports)
            file.write_text("calls\n10\n")
            with self.assertRaisesRegex(ValueError, "missing fields"):
                fm.profiles([file])


if __name__ == "__main__":
    unittest.main()
