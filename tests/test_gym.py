"""Run the compiled program against disposable data."""
import subprocess
import tempfile
import unittest
from pathlib import Path

EXE = Path(__file__).resolve().parents[1] / "main.exe"


class GymTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        for key, text in {
            "date": "student abc\nboss xyz", "admin": "boss\nreserved\n",
            "list": "11\n001" + "000" * 10, "filen": "NOTICE",
            "statistics": "111", "mem": "student 11\nstudent 1\n", "log": "",
        }.items():
            self.write(key, text)

    def write(self, key, text):
        (self.root / (key + ".txt")).write_text(text, encoding="utf8")

    def read(self, key):
        return (self.root / (key + ".txt")).read_text(encoding="utf8")

    def play(self, lines, code=0):
        process = subprocess.run([EXE], cwd=self.root, input=lines, encoding="utf8",
                                 capture_output=True, timeout=5)
        self.assertEqual(process.returncode, code, process.stdout)
        return process.stdout

    def test_menu(self):
        out = self.play("student\nabc\n0\nq\n\n99\nx\n\n0\n\n7\n")
        self.assertEqual(out.count("NOTICE"), 2)
        self.assertEqual(out.count("Function not exist."), 1)

    def test_login(self):
        out = self.play("student\nabcdef\nstudent\nabc\n7\n")
        self.assertEqual(out.count("Invalid password"), 1)
        self.assertIn("login_username:student", self.read("log"))
        self.play("student\nbad\n" * 5, 1)

    def test_registration(self):
        out = self.play("reserved\nabc\nY\nabc\nxyz\nY\n0\n\n7\n")
        self.assertIn("Registration failed", out)
        self.assertIn("NOTICE", out)
        self.assertNotIn("reserved", self.read("date"))
        self.assertIn("abc\txyz", self.read("date"))

    def test_admin(self):
        out = self.play("student\nabc\n3\n\n4\n\n5\n\n6\n\n1145141919\n\n7\n")
        self.assertEqual(out.count("Admin only."), 5)
        self.assertIn("NOTICE", self.play("boss\nxyz\n1145141919\nboss\nxyz\n0\n\n7\n"))

    def test_reservation(self):
        out = self.play("boss\nxyz\n1\n\n2\n11\n2\n\n2\n11\n2\n\n4\n\n7\n")
        self.assertEqual(out.count("Unavailable"), 1)
        self.assertEqual(out.count("reservation done"), 1)
        self.assertIn("Stadium unavailable", out)
        self.assertIn("Stadium No.11 Total Reservation Number: 2", out)
        self.assertEqual(self.read("list").splitlines()[-1], "010")

    def test_bad_input(self):
        before = self.read("list")
        for pair in ("0\n1", "12\n1", "1\n4", "-1\n2", "x\n2"):
            self.assertIn("Invalid stadium", self.play("student\nabc\n2\n" + pair + "\n\n7\n"))
        self.assertEqual(self.read("list"), before)
        for invalid in ("64\n" + "000\n" * 64, "2\n000", "1\n0x0"):
            self.write("list", invalid)
            self.assertIn("list.txt error", self.play("boss\nxyz\n3\n\n7\n"))
            self.assertEqual(self.read("list"), invalid)

    def test_manage(self):
        out = self.play("boss\nxyz\n3\n2\n\n3\n1\n\n5\n\n6\n2\n公告\n\n0\n\n7\n")
        self.assertIn("login_username:boss", out)
        self.assertEqual(self.read("list").splitlines(), ["12"] + ["000"] * 12)
        self.assertEqual(self.read("filen"), "公告")
        self.play("boss\nxyz\n6\n2\n" + "x" * 10001 + "\n\n7\n")
        self.assertEqual(self.read("filen"), "公告")

    def test_clean(self):
        for key in ("date", "admin", "statistics", "mem"):
            self.write(key, "")
        self.play("new\nabc\nY\n2\n11\n2\n\n7\n")
        self.write("admin", "new")
        out = self.play("new\nabc\n4\n\n7\n")
        self.assertIn("Stadium No.11 Total Reservation Number: 1", out)


if __name__ == "__main__":
    unittest.main()
