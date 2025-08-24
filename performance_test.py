#!/usr/bin/env python3
"""
Quick performance test for the binary search library.

This script provides a simple way to test the performance of the
binary search implementation with some basic comparisons.
"""

import time
import random
import binary_search


def quick_performance_test():
    """Run a quick performance comparison."""
    print("Binary Search Library - Quick Performance Test")
    print("=" * 50)
    
    # Test sizes
    sizes = [1000, 10000, 100000]
    
    for size in sizes:
        print(f"\nTesting with {size:,} elements:")
        print("-" * 30)
        
        # Generate test data
        data = sorted(random.sample(range(size * 10), size))
        searcher = binary_search.SortedVectorSearchInt(data)
        
        # Test targets (mix of existing and non-existing)
        test_targets = random.sample(data, min(100, size // 10))
        test_targets.extend([size * 20, size * 21, size * 22])  # Non-existing
        
        # Time binary search
        start_time = time.perf_counter()
        found_count = 0
        for target in test_targets:
            if searcher.search(target) is not None:
                found_count += 1
        binary_time = time.perf_counter() - start_time
        
        # Time linear search for comparison
        start_time = time.perf_counter()
        linear_found = 0
        for target in test_targets:
            try:
                data.index(target)
                linear_found += 1
            except ValueError:
                pass
        linear_time = time.perf_counter() - start_time
        
        # Results
        print(f"Binary search: {binary_time * 1000:.2f} ms ({found_count} found)")
        print(f"Linear search: {linear_time * 1000:.2f} ms ({linear_found} found)")
        print(f"Speedup: {linear_time / binary_time:.1f}x faster")
        print(f"Searches per second: {len(test_targets) / binary_time:,.0f}")


def type_comparison_test():
    """Compare performance across different data types."""
    print("\n" + "=" * 50)
    print("Data Type Performance Comparison")
    print("=" * 50)
    
    size = 10000
    searches = 1000
    
    # Integer test
    int_data = sorted(random.sample(range(size * 10), size))
    int_searcher = binary_search.SortedVectorSearchInt(int_data)
    int_targets = random.sample(int_data, searches)
    
    start_time = time.perf_counter()
    for target in int_targets:
        int_searcher.search(target)
    int_time = time.perf_counter() - start_time
    
    # Float test
    float_data = sorted([random.uniform(0, size * 10) for _ in range(size)])
    float_searcher = binary_search.SortedVectorSearchFloat(float_data)
    float_targets = random.sample(float_data, searches)
    
    start_time = time.perf_counter()
    for target in float_targets:
        float_searcher.search(target)
    float_time = time.perf_counter() - start_time
    
    # String test
    string_data = sorted([f"item_{i:06d}" for i in range(size)])
    string_searcher = binary_search.SortedVectorSearchString(string_data)
    string_targets = random.sample(string_data, searches)
    
    start_time = time.perf_counter()
    for target in string_targets:
        string_searcher.search(target)
    string_time = time.perf_counter() - start_time
    
    print(f"\nPerformance with {size:,} elements, {searches} searches:")
    print(f"Integer:  {int_time * 1000:.2f} ms ({searches / int_time:,.0f} searches/sec)")
    print(f"Float:    {float_time * 1000:.2f} ms ({searches / float_time:,.0f} searches/sec)")
    print(f"String:   {string_time * 1000:.2f} ms ({searches / string_time:,.0f} searches/sec)")


def operations_test():
    """Test different operations."""
    print("\n" + "=" * 50)
    print("Operations Performance Test")
    print("=" * 50)
    
    # Construction test
    sizes = [10000, 50000, 100000]
    print("\nConstruction time:")
    for size in sizes:
        data = [random.randint(1, size * 10) for _ in range(size)]
        
        start_time = time.perf_counter()
        searcher = binary_search.SortedVectorSearchInt(data)
        construction_time = time.perf_counter() - start_time
        
        print(f"  {size:,} elements: {construction_time * 1000:.2f} ms")
    
    # Addition test
    print("\nElement addition:")
    searcher = binary_search.SortedVectorSearchInt()
    
    # Single additions
    start_time = time.perf_counter()
    for _ in range(1000):
        searcher.add(random.randint(1, 10000))
    single_add_time = time.perf_counter() - start_time
    
    print(f"  1000 single adds: {single_add_time * 1000:.2f} ms")
    
    # Batch addition
    batch_data = [random.randint(1, 10000) for _ in range(1000)]
    start_time = time.perf_counter()
    searcher.add_range(batch_data)
    batch_add_time = time.perf_counter() - start_time
    
    print(f"  1000 batch add: {batch_add_time * 1000:.2f} ms")
    print(f"  Final size: {len(searcher):,} elements")


if __name__ == "__main__":
    quick_performance_test()
    type_comparison_test()
    operations_test()
    
    print("\n" + "=" * 50)
    print("Test completed!")
    print("For more detailed benchmarks, run: python3 benchmarks.py")
