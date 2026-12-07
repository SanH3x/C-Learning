# Ignore o erro no pybind11, como a lib está instalado no projeto e não no venv, o setup.py demonstra o erro

import os
import shutil
import sys
import sysconfig

from setuptools import Extension, setup
import pybind11


platform_name = sysconfig.get_platform().lower()

is_gnu = (
    sys.platform != "win32"
    or any(token in platform_name for token in ("mingw", "msys", "ucrt"))
    or os.environ.get("MSYSTEM", "").upper()
    in {"UCRT64", "MINGW64", "CLANG64", "CLANGARM64"}
    or shutil.which("g++") is not None
)

compile_args = ["-O3", "-std=c++17"] if is_gnu else ["/O2", "/std:c++17"]

ext_modules = [
    Extension(
        "cpp_preprocess",
        sources=["cpp/preprocess.cpp"],
        include_dirs=[pybind11.get_include()],
        language="c++",
        extra_compile_args=compile_args,
    )
]

setup(
    name="cpp-pandas-preprocess",
    version="0.1.0",
    ext_modules=ext_modules,
)