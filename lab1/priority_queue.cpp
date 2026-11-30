#include "priority_queue.h"

bool PriorityQueue::empty() const noexcept {
    return data_.empty();
}

PriorityQueue::size_type PriorityQueue::size() const noexcept {
    return data_.size();
}

void PriorityQueue::clear() noexcept {
    data_.clear();
}

void PriorityQueue::reserve(size_type n) {
    data_.reserve(n);
}

bool PriorityQueue::is_max_heap() const noexcept {
    return is_max_heap_;
}

PriorityQueue::PriorityQueue() : is_max_heap_(true) {
}

PriorityQueue::PriorityQueue(bool max_heap) : is_max_heap_(max_heap) {
}

PriorityQueue::PriorityQueue(const std::vector<value_type> &data, bool max_heap) : is_max_heap_(max_heap) {
    for (value_type v: data) {
        push(v);
    }
}

bool PriorityQueue::higher_priority(value_type a, value_type b) const noexcept {
    if (is_max_heap_) {
        return a > b;
    } else {
        return a < b;
    }
}

void PriorityQueue::sift_up(size_type i) {
    while (i > 0) {
        size_type parent = (i - 1) / 2;
        if (higher_priority(data_[i], data_[parent])) {
            std::swap(data_[i], data_[parent]);
            i = parent;
        } else {
            break;
        }
    }
}

void PriorityQueue::push(value_type x) {
    data_.push_back(x);
    sift_up(size() - 1);
}

void PriorityQueue::sift_down(size_type i) {
    while (2 * i + 1 < size()) {
        size_type left = 2 * i + 1;
        size_type right = 2 * i + 2;
        size_type best_child = left;
        if (right < size() && higher_priority(data_[right], data_[left])) {
            best_child = right;
        }
        if (higher_priority(data_[best_child], data_[i])) {
            std::swap(data_[best_child], data_[i]);
            i = best_child;
        } else {
            break;
        }
    }
}

void PriorityQueue::pop() {
    if (empty()) {
        throw std::out_of_range("PriorityQueue is empty!");
    }
    std::swap(data_[0], data_.back());
    data_.pop_back();
    if (!empty()) {
        sift_down(0);
    }
}

const PriorityQueue::value_type &PriorityQueue::top() const {
    if (empty()) {
        throw std::out_of_range("PriorityQueue is empty!");
    }
    return data_[0];
}

PriorityQueue::~PriorityQueue() {
}

PriorityQueue::PriorityQueue(const PriorityQueue &other) : data_(other.data_), is_max_heap_(other.is_max_heap_) {
}

PriorityQueue::PriorityQueue(PriorityQueue &&other) noexcept : data_(std::move(other.data_)),
                                                               is_max_heap_(other.is_max_heap_) {
    other.data_.clear();
}

PriorityQueue &PriorityQueue::operator=(const PriorityQueue &other) {
    if (this != &other) {
        data_ = other.data_;
        is_max_heap_ = other.is_max_heap_;
    }
    return *this;
}

PriorityQueue &PriorityQueue::operator=(PriorityQueue &&other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        is_max_heap_ = other.is_max_heap_;
    }
    return *this;
}

bool PriorityQueue::operator==(const PriorityQueue &rhs) const noexcept {
    return is_max_heap_ == rhs.is_max_heap_ && data_ == rhs.data_;
}

bool PriorityQueue::operator!=(const PriorityQueue &rhs) const noexcept {
    return !(*this == rhs);
}

std::ostream &operator<<(std::ostream &os, const PriorityQueue &pq) {
    os << "[";
    for (size_t i = 0; i < pq.size(); i++) {
        os << pq.data_[i];
        if (i < pq.size() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}
