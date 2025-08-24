// python_bindings.cpp
// Compile with: c++ -O3 -Wall -shared -std=c++17 -fPIC `python3 -m pybind11 --includes` python_bindings.cpp -o binary_search`python3-config --extension-suffix`

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>        // Automatic conversion for STL containers
#include <pybind11/operators.h>  // Support for operator overloading
#include <pybind11/iostream.h>   // For py::print functionality
#include "binary_search.hpp"     // Include our C++ header

namespace py = pybind11;

/**
 * @brief Template function to bind SortedVectorSearch for a specific type
 * 
 * This allows us to easily create bindings for multiple types
 */
template<typename T>
void bind_sorted_vector_search(py::module& m, const std::string& type_suffix) {
    std::string class_name = "SortedVectorSearch" + type_suffix;
    
    // Bind the Searchable interface (abstract base class)
    py::class_<Searchable<T>>(m, ("Searchable" + type_suffix).c_str())
        .def("search", &Searchable<T>::search, 
             "Search for an element in the collection",
             py::arg("target"))
        .def("size", &Searchable<T>::size, 
             "Get the number of elements in the collection")
        .def("empty", &Searchable<T>::empty, 
             "Check if the collection is empty");
    
    // Bind the concrete SortedVectorSearch class
    py::class_<SortedVectorSearch<T>, Searchable<T>>(m, class_name.c_str())
        // Constructors
        .def(py::init<>(), 
             "Create an empty sorted vector searcher")
        .def(py::init<std::vector<T>>(), 
             "Create a searcher from a list of elements",
             py::arg("elements"))
        
        // Main search method
        .def("search", &SortedVectorSearch<T>::search, 
             "Perform binary search for a target element. "
             "Returns the index if found, None otherwise.",
             py::arg("target"))
        
        // Collection management methods
        .def("add", &SortedVectorSearch<T>::add, 
             "Add an element to the collection",
             py::arg("element"))
        .def("add_range", &SortedVectorSearch<T>::add_range, 
             "Add multiple elements to the collection",
             py::arg("elements"))
        .def("remove", &SortedVectorSearch<T>::remove, 
             "Remove all occurrences of an element. Returns the count of removed elements.",
             py::arg("element"))
        .def("clear", &SortedVectorSearch<T>::clear, 
             "Remove all elements from the collection")
        
        // Query methods
        .def("contains", &SortedVectorSearch<T>::contains, 
             "Check if an element exists in the collection",
             py::arg("element"))
        .def("size", &SortedVectorSearch<T>::size, 
             "Get the number of elements")
        .def("empty", &SortedVectorSearch<T>::empty, 
             "Check if the collection is empty")
        .def("at", &SortedVectorSearch<T>::at, 
             "Get the element at a specific index (after sorting)",
             py::arg("index"))
        .def("get_sorted_data", &SortedVectorSearch<T>::get_sorted_data, 
             "Get the sorted data as a list",
             py::return_value_policy::copy)
        
        // Python special methods
        .def("__len__", &SortedVectorSearch<T>::size)
        .def("__contains__", &SortedVectorSearch<T>::contains)
        .def("__getitem__", &SortedVectorSearch<T>::at)
        .def("__bool__", [](const SortedVectorSearch<T>& s) { return !s.empty(); })
        .def("__repr__", [](const SortedVectorSearch<T>& s) {
            return "<SortedVectorSearch with " + std::to_string(s.size()) + " elements>";
        });
}

/**
 * @brief Main module definition for pybind11
 */
PYBIND11_MODULE(binary_search, m) {
    m.doc() = R"pbdoc(
        High-Performance Binary Search Module
        ======================================
        
        This module provides a C++ implementation of binary search with Python bindings.
        
        Features:
        - Generic binary search algorithm with O(log n) time complexity
        - Support for multiple data types (int, float, string)
        - Automatic sorting of input data
        - Object-oriented design with clean interface
        
        Example usage:
            >>> import binary_search
            >>> searcher = binary_search.SortedVectorSearchInt([64, 34, 25, 12, 22, 11, 90])
            >>> index = searcher.search(22)
            >>> if index is not None:
            ...     print(f"Found at index: {index}")
            >>> searcher.add(50)
            >>> print(22 in searcher)  # True
    )pbdoc";
    
    // Bind the class for different types
    bind_sorted_vector_search<int>(m, "Int");
    bind_sorted_vector_search<double>(m, "Float");
    bind_sorted_vector_search<std::string>(m, "String");
    
    // Factory functions for convenience
    m.def("create_int_searcher", 
          [](std::vector<int> elements) {
              return SortedVectorSearch<int>(elements);
          },
          "Create an integer searcher from a list",
          py::arg("elements") = std::vector<int>{});
    
    m.def("create_float_searcher", 
          [](std::vector<double> elements) {
              return SortedVectorSearch<double>(elements);
          },
          "Create a float searcher from a list",
          py::arg("elements") = std::vector<double>{});
    
    m.def("create_string_searcher", 
          [](std::vector<std::string> elements) {
              return SortedVectorSearch<std::string>(elements);
          },
          "Create a string searcher from a list",
          py::arg("elements") = std::vector<std::string>{});
    
    // Module-level demonstration function
    m.def("run_demo", []() {
        py::print("=== Binary Search Demo ===");
        
        // Integer example
        SortedVectorSearch<int> int_search({64, 34, 25, 12, 22, 11, 90});
        auto result = int_search.search(22);
        if (result) {
            py::print("Found 22 at index:", *result);
        }
        
        // String example
        SortedVectorSearch<std::string> str_search({"apple", "banana", "cherry", "date"});
        auto str_result = str_search.search("banana");
        if (str_result) {
            py::print("Found 'banana' at index:", *str_result);
        }
        
        py::print("Demo complete!");
    }, "Run a demonstration of the binary search functionality");
    
    // Version information
    m.attr("__version__") = "1.0.0";
    m.attr("__author__") = "C++ Binary Search Library";
}

/* 
Setup.py for building the module:
================================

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

Python usage example after building:
====================================

import binary_search

# Create a searcher for integers
searcher = binary_search.SortedVectorSearchInt([64, 34, 25, 12, 22, 11, 90])

# Search for an element
index = searcher.search(22)
if index is not None:
    print(f"Found 22 at index: {index}")
    print(f"Element at that index: {searcher[index]}")

# Add more elements
searcher.add(50)
searcher.add_range([75, 80, 85])

# Check if element exists
if 50 in searcher:
    print("50 is in the collection")

# Get sorted data
sorted_list = searcher.get_sorted_data()
print(f"Sorted data: {sorted_list}")

# String searcher example
str_searcher = binary_search.create_string_searcher(["apple", "banana", "cherry"])
str_searcher.add("date")
if str_searcher.contains("banana"):
    print("Found banana!")

*/