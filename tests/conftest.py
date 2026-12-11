import os
import sys

if sys.platform == "win32":
    os.add_dll_directory(r"C:\msys2\ucrt64\bin")