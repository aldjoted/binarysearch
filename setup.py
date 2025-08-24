from pybind11.setup_helpers import Pybind11Extension, build_ext
from setuptools import setup

ext_modules = [
    Pybind11Extension(
        "binary_search",
        ["python_bindings.cpp"],
        include_dirs=["."],
        cxx_std=17,
        extra_compile_args=["-O3", "-Wall"]
    ),
]

setup(
    name="binary_search",
    ext_modules=ext_modules,
    cmdclass={"build_ext": build_ext},
    zip_safe=False,
)