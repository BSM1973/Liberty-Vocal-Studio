import json
import unittest

from release_manifest import parse_moduleinfo


class ModuleInfoTest(unittest.TestCase):
    def test_strict_json(self):
        self.assertEqual(parse_moduleinfo('{"Version":"0.9.0"}'), {"Version": "0.9.0"})

    def test_nested_trailing_commas_and_windows_newlines(self):
        source = '{\r\n"Version":"0.9.0", "Classes":[{"Name":"Vocal Studio",},],\r\n}'
        self.assertEqual(parse_moduleinfo(source), {
            "Version": "0.9.0", "Classes": [{"Name": "Vocal Studio"}]
        })

    def test_strings_unchanged(self):
        source = r'{"Version":"0.9.0","Name":"A,} B,] \"quote\" \\",}'
        self.assertEqual(parse_moduleinfo(source)["Name"], 'A,} B,] "quote" \\')

    def test_reject_other_invalid_syntax(self):
        for source in ['{"Version":}', '{"Version":"0.9.0" "Name":"x"}', '{"Version":unquoted}', '{"Version":"unterminated}']:
            with self.subTest(source=source):
                with self.assertRaises(json.JSONDecodeError):
                    parse_moduleinfo(source)


if __name__ == "__main__":
    unittest.main()
