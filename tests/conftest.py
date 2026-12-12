import os
import sys

sys.path.insert(0, os.path.abspath("build"))

if sys.platform == "win32":
    os.add_dll_directory(r"C:\msys2\ucrt64\bin")