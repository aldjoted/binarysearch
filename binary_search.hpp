// binary_search.hpp
#ifndef BINARY_SEARCH_HPP
#define BINARY_SEARCH_HPP

#include <vector>
#include <optional>
#include <algorithm>
#include <stdexcept>
#include <memory>

/**
 * @brief Abstract base class defining the interface for searchable collections.
 * 
 * This interface demonstrates the OOP principle of Abstraction by defining
 * a contract that all searchable collections must implement.
 * 
 * @tparam T The type of elements in the collection
 */
template<typename T>
class Searchable {
public:
    /**
     * @brief Pure virtual method for searching an element in the collection
     * 
     * @param target The element to search for
     * @return std::optional<size_t> The index of the found element, or std::nullopt if not found
     */
    virtual std::optional<size_t> search(const T& target) const = 0;
    
    /**
     * @brief Virtual destructor to ensure proper cleanup in derived classes
     */
    virtual ~Searchable() = default;
    
    /**
     * @brief Get the size of the collection
     * @return size_t The number of elements in the collection
     */
    virtual size_t size() const = 0;
    
    /**
     * @brief Check if the collection is empty
     * @return bool True if the collection is empty, false otherwise
     */
    virtual bool empty() const = 0;
};

/**
 * @brief Concrete implementation of Searchable using a sorted vector with binary search.
 * 
 * This class demonstrates key OOP principles:
 * - Encapsulation: The internal vector is private and accessed through public methods
 * - Inheritance: Implements the Searchable interface
 * - Abstraction: Hides the complexity of binary search behind a simple interface
 * 
 * @tparam T The type of elements (must be comparable with <)
 */
template<typename T>
class SortedVectorSearch : public Searchable<T> {
private:
    /**
     * @brief The encapsulated sorted vector containing the data
     */
    std::vector<T> data_;
    
    /**
     * @brief Flag to track if the vector is sorted
     */
    mutable bool is_sorted_ = false;
    
    /**
     * @brief Ensures the internal vector is sorted
     */
    void ensure_sorted() const {
        if (!is_sorted_) {
            std::sort(const_cast<std::vector<T>&>(data_).begin(), 
                     const_cast<std::vector<T>&>(data_).end());
            is_sorted_ = true;
        }
    }
    
public:
    /**
     * @brief Default constructor - creates an empty searchable collection
     */
    SortedVectorSearch() = default;
    
    /**
     * @brief Constructor from an existing vector
     * 
     * @param vec The vector to initialize the collection with (will be sorted internally)
     */
    explicit SortedVectorSearch(std::vector<T> vec) 
        : data_(std::move(vec)), is_sorted_(false) {
        ensure_sorted();
    }
    
    /**
     * @brief Constructor with initializer list for convenience
     * 
     * @param init_list Initializer list of elements
     */
    SortedVectorSearch(std::initializer_list<T> init_list)
        : data_(init_list), is_sorted_(false) {
        ensure_sorted();
    }
    
    /**
     * @brief Copy constructor
     */
    SortedVectorSearch(const SortedVectorSearch& other) = default;
    
    /**
     * @brief Move constructor
     */
    SortedVectorSearch(SortedVectorSearch&& other) noexcept = default;
    
    /**
     * @brief Copy assignment operator
     */
    SortedVectorSearch& operator=(const SortedVectorSearch& other) = default;
    
    /**
     * @brief Move assignment operator
     */
    SortedVectorSearch& operator=(SortedVectorSearch&& other) noexcept = default;
    
    /**
     * @brief Implements the binary search algorithm
     * 
     * Time Complexity: O(log n)
     * Space Complexity: O(1)
     * 
     * @param target The element to search for
     * @return std::optional<size_t> The index if found, std::nullopt otherwise
     */
    std::optional<size_t> search(const T& target) const override {
        ensure_sorted();
        
        if (data_.empty()) {
            return std::nullopt;
        }
        
        // Binary search implementation following the specified algorithm
        size_t start = 0;
        size_t end = data_.size() - 1;
        
        while (start <= end) {
            // Calculate middle index avoiding potential overflow
            size_t mid = start + (end - start) / 2;
            
            // Compare the middle element with the target
            if (data_[mid] == target) {
                // Target found, return the index
                return mid;
            }
            else if (data_[mid] < target) {
                // Target is in the right half
                start = mid + 1;
            }
            else {
                // Target is in the left half
                // Handle underflow when mid is 0
                if (mid == 0) {
                    break;
                }
                end = mid - 1;
            }
        }
        
        // Target not found
        return std::nullopt;
    }
    
    /**
     * @brief Add an element to the collection
     * 
     * @param element The element to add
     */
    void add(const T& element) {
        data_.push_back(element);
        is_sorted_ = false;
    }
    
    /**
     * @brief Add multiple elements to the collection
     * 
     * @param elements Vector of elements to add
     */
    void add_range(const std::vector<T>& elements) {
        data_.insert(data_.end(), elements.begin(), elements.end());
        is_sorted_ = false;
    }
    
    /**
     * @brief Remove all occurrences of an element
     * 
     * @param element The element to remove
     * @return size_t Number of elements removed
     */
    size_t remove(const T& element) {
        ensure_sorted();
        auto [first, last] = std::equal_range(data_.begin(), data_.end(), element);
        size_t count = std::distance(first, last);
        data_.erase(first, last);
        return count;
    }
    
    /**
     * @brief Clear all elements from the collection
     */
    void clear() {
        data_.clear();
        is_sorted_ = true;  // Empty vector is sorted
    }
    
    /**
     * @brief Get the size of the collection
     * 
     * @return size_t The number of elements
     */
    size_t size() const override {
        return data_.size();
    }
    
    /**
     * @brief Check if the collection is empty
     * 
     * @return bool True if empty, false otherwise
     */
    bool empty() const override {
        return data_.empty();
    }
    
    /**
     * @brief Check if an element exists in the collection
     * 
     * @param element The element to check
     * @return bool True if the element exists, false otherwise
     */
    bool contains(const T& element) const {
        return search(element).has_value();
    }
    
    /**
     * @brief Get a const reference to the internal sorted data
     * 
     * @return const std::vector<T>& Reference to the sorted vector
     */
    const std::vector<T>& get_sorted_data() const {
        ensure_sorted();
        return data_;
    }
    
    /**
     * @brief Get the element at a specific index
     * 
     * @param index The index to access
     * @return T The element at the given index
     * @throws std::out_of_range if index is out of bounds
     */
    T at(size_t index) const {
        if (index >= data_.size()) {
            throw std::out_of_range("Index out of range");
        }
        ensure_sorted();
        return data_[index];
    }
    
    /**
     * @brief Virtual destructor
     */
    virtual ~SortedVectorSearch() = default;
};

/**
 * @brief Factory function to create a SortedVectorSearch instance
 * 
 * This function template demonstrates the factory pattern and automatic
 * template deduction (C++17 feature).
 * 
 * @tparam T The element type (automatically deduced)
 * @param elements Vector of elements to initialize with
 * @return std::unique_ptr<Searchable<T>> Pointer to the created instance
 */
template<typename T>
std::unique_ptr<Searchable<T>> create_sorted_searcher(std::vector<T> elements) {
    return std::make_unique<SortedVectorSearch<T>>(std::move(elements));
}

// Example usage and test functions
namespace BinarySearchExamples {
    
    /**
     * @brief Demonstrates basic usage of the SortedVectorSearch class
     */
    inline void demonstrate_usage() {
        // Example with integers
        SortedVectorSearch<int> int_searcher({64, 34, 25, 12, 22, 11, 90, 88, 45, 30});
        
        // Search for existing element
        if (auto index = int_searcher.search(22)) {
            // Element found at index
            // Note: index might be different after sorting
        }
        
        // Search for non-existing element
        if (!int_searcher.search(100)) {
            // Element not found
        }
        
        // Example with strings
        SortedVectorSearch<std::string> string_searcher;
        string_searcher.add("apple");
        string_searcher.add("banana");
        string_searcher.add("cherry");
        
        // Using polymorphism through the interface
        std::unique_ptr<Searchable<double>> poly_searcher = 
            std::make_unique<SortedVectorSearch<double>>(
                std::vector<double>{3.14, 2.71, 1.41, 1.73});
        
        auto result = poly_searcher->search(2.71);
    }
}

#endif // BINARY_SEARCH_HPP