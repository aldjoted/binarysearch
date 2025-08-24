#!/usr/bin/env python3
"""
Example usage of the binary search library.

This file demonstrates various ways to use the high-performance binary search
implementation with different data types and operations.
"""

import binary_search


def basic_integer_example():
    """Demonstrate basic integer operations."""
    print("=== Basic Integer Example ===")
    
    # Create a searcher with some numbers
    numbers = [64, 34, 25, 12, 22, 11, 90, 88, 45, 30]
    searcher = binary_search.SortedVectorSearchInt(numbers)
    
    print(f"Original numbers: {numbers}")
    print(f"Sorted numbers: {searcher.get_sorted_data()}")
    print(f"Collection size: {len(searcher)}")
    
    # Search for existing elements
    search_targets = [22, 90, 11, 100]
    for target in search_targets:
        index = searcher.search(target)
        if index is not None:
            print(f"✓ Found {target} at index {index}")
        else:
            print(f"✗ {target} not found")
    
    # Demonstrate Pythonic operations
    print(f"Is 22 in collection? {22 in searcher}")
    print(f"Is 100 in collection? {100 in searcher}")
    print(f"Element at index 0 (smallest): {searcher[0]}")
    print(f"Element at index -1 would be: {searcher[len(searcher)-1]}")
    print()


def string_operations_example():
    """Demonstrate string operations."""
    print("=== String Operations Example ===")
    
    # Create a string searcher
    fruits = ["apple", "banana", "cherry", "date", "elderberry", "fig"]
    fruit_searcher = binary_search.SortedVectorSearchString(fruits)
    
    print(f"Fruits: {fruit_searcher.get_sorted_data()}")
    
    # Search operations
    search_fruits = ["banana", "grape", "apple", "zzz"]
    for fruit in search_fruits:
        if fruit in fruit_searcher:
            index = fruit_searcher.search(fruit)
            print(f"✓ '{fruit}' found at index {index}")
        else:
            print(f"✗ '{fruit}' not available")
    
    # Add new fruits
    fruit_searcher.add("grape")
    fruit_searcher.add_range(["kiwi", "lemon", "mango"])
    print(f"After adding more fruits: {fruit_searcher.get_sorted_data()}")
    print()


def dynamic_operations_example():
    """Demonstrate dynamic add/remove operations."""
    print("=== Dynamic Operations Example ===")
    
    # Start with empty searcher
    searcher = binary_search.SortedVectorSearchFloat()
    print(f"Initial size: {len(searcher)}")
    
    # Add elements one by one
    values = [3.14, 2.71, 1.41, 1.73, 0.57, 2.23]
    for value in values:
        searcher.add(value)
        print(f"Added {value}, size now: {len(searcher)}")
    
    print(f"Final sorted data: {searcher.get_sorted_data()}")
    
    # Remove elements
    to_remove = [1.41, 9.99, 3.14]
    for value in to_remove:
        removed_count = searcher.remove(value)
        if removed_count > 0:
            print(f"Removed {removed_count} occurrence(s) of {value}")
        else:
            print(f"Could not remove {value} (not found)")
    
    print(f"After removal: {searcher.get_sorted_data()}")
    print()


def factory_functions_example():
    """Demonstrate using factory functions."""
    print("=== Factory Functions Example ===")
    
    # Create searchers using factory functions
    int_searcher = binary_search.create_int_searcher([100, 50, 200, 25, 75])
    float_searcher = binary_search.create_float_searcher([1.1, 2.2, 3.3, 4.4])
    string_searcher = binary_search.create_string_searcher(["zebra", "alpha", "beta"])
    
    print(f"Integer searcher: {int_searcher.get_sorted_data()}")
    print(f"Float searcher: {float_searcher.get_sorted_data()}")
    print(f"String searcher: {string_searcher.get_sorted_data()}")
    
    # Demonstrate searching
    print(f"Search for 75 in integers: {int_searcher.search(75)}")
    print(f"Search for 2.2 in floats: {float_searcher.search(2.2)}")
    print(f"Search for 'beta' in strings: {string_searcher.search('beta')}")
    print()


def performance_comparison():
    """Demonstrate performance with larger datasets."""
    print("=== Performance Demonstration ===")
    
    # Create a large dataset
    import time
    import random
    
    # Generate random data
    large_dataset = [random.randint(1, 10000) for _ in range(1000)]
    searcher = binary_search.SortedVectorSearchInt(large_dataset)
    
    print(f"Created searcher with {len(searcher)} elements")
    
    # Perform multiple searches and time them
    search_targets = [random.choice(large_dataset) for _ in range(100)]
    
    start_time = time.time()
    found_count = 0
    for target in search_targets:
        if searcher.search(target) is not None:
            found_count += 1
    end_time = time.time()
    
    print(f"Performed {len(search_targets)} searches")
    print(f"Found {found_count} elements")
    print(f"Time taken: {(end_time - start_time) * 1000:.2f} milliseconds")
    print(f"Average time per search: {((end_time - start_time) * 1000) / len(search_targets):.4f} ms")
    print()


def error_handling_example():
    """Demonstrate error handling."""
    print("=== Error Handling Example ===")
    
    searcher = binary_search.SortedVectorSearchInt([1, 2, 3, 4, 5])
    
    try:
        # Valid access
        print(f"Element at index 0: {searcher.at(0)}")
        print(f"Element at index 4: {searcher.at(4)}")
        
        # Invalid access - will raise exception
        print(f"Element at index 10: {searcher.at(10)}")
    except IndexError as e:
        print(f"Caught expected error: {e}")
    
    # Demonstrate graceful handling of non-existent elements
    result = searcher.search(999)
    if result is None:
        print("Element 999 not found - returned None (no exception)")
    
    print()


def main():
    """Run all examples."""
    print("High-Performance Binary Search Library - Examples")
    print("=" * 50)
    print()
    
    # Run built-in demo first
    print("=== Built-in Demo ===")
    binary_search.run_demo()
    print()
    
    # Run custom examples
    basic_integer_example()
    string_operations_example()
    dynamic_operations_example()
    factory_functions_example()
    performance_comparison()
    error_handling_example()
    
    print("All examples completed successfully!")


if __name__ == "__main__":
    main()
