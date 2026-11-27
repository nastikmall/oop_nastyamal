#include <gtest/gtest.h>
#include "priority_queue.h"
#include <stdexcept>
#include <sstream>
#include <climits>

// ТЕСТЫ КОНСТРУКТОРОВ

TEST(PriorityQueueTest, DefaultConstructorCreatesMaxHeap) {
    PriorityQueue pq;
    EXPECT_TRUE(pq.is_max_heap());
    EXPECT_TRUE(pq.empty());
    EXPECT_EQ(pq.size(), 0);
}

TEST(PriorityQueueTest, ConstructorWithTrueCreatesMaxHeap) {
    PriorityQueue pq(true);
    EXPECT_TRUE(pq.is_max_heap());
}

TEST(PriorityQueueTest, ConstructorWithFalseCreatesMinHeap) {
    PriorityQueue pq(false);
    EXPECT_FALSE(pq.is_max_heap());
}

TEST(PriorityQueueTest, ConstructorFromVectorMaxHeap) {
    std::vector<int> data = {5, 10, 3, 8, 1};
    PriorityQueue pq(data);
    EXPECT_TRUE(pq.is_max_heap());
    EXPECT_EQ(pq.size(), 5);
    EXPECT_EQ(pq.top(), 10);
}

TEST(PriorityQueueTest, ConstructorFromVectorMinHeap) {
    std::vector<int> data = {5, 10, 3, 8, 1};
    PriorityQueue pq(data, false);
    EXPECT_FALSE(pq.is_max_heap());
    EXPECT_EQ(pq.size(), 5);
    EXPECT_EQ(pq.top(), 1);
}

TEST(PriorityQueueTest, ConstructorFromEmptyVector) {
    std::vector<int> data;
    PriorityQueue pq(data);
    EXPECT_TRUE(pq.empty());
    EXPECT_EQ(pq.size(), 0);
}

// ТЕСТЫ МЕТОДА push()

TEST(PriorityQueueTest, PushToMaxHeap) {
    PriorityQueue pq;
    pq.push(10);
    pq.push(5);
    pq.push(20);

    EXPECT_EQ(pq.size(), 3);
    EXPECT_EQ(pq.top(), 20);
}

TEST(PriorityQueueTest, PushToMinHeap) {
    PriorityQueue pq(false);
    pq.push(10);
    pq.push(5);
    pq.push(20);

    EXPECT_EQ(pq.size(), 3);
    EXPECT_EQ(pq.top(), 5);
}

TEST(PriorityQueueTest, PushDuplicateElements) {
    PriorityQueue pq;
    pq.push(5);
    pq.push(5);
    pq.push(5);

    EXPECT_EQ(pq.size(), 3);
    EXPECT_EQ(pq.top(), 5);
}

TEST(PriorityQueueTest, PushMinMaxIntValues) {
    PriorityQueue pq;
    pq.push(INT_MAX);
    pq.push(INT_MIN);
    pq.push(0);

    EXPECT_EQ(pq.size(), 3);
    EXPECT_EQ(pq.top(), INT_MAX);

    pq.pop();
    pq.pop();
    EXPECT_EQ(pq.top(), INT_MIN);
}

// ТЕСТЫ МЕТОДА pop()

TEST(PriorityQueueTest, PopFromMaxHeap) {
    PriorityQueue pq;
    pq.push(10);
    pq.push(5);
    pq.push(20);

    pq.pop();
    EXPECT_EQ(pq.top(), 10);
    EXPECT_EQ(pq.size(), 2);

    pq.pop();
    EXPECT_EQ(pq.top(), 5);
    EXPECT_EQ(pq.size(), 1);
}

TEST(PriorityQueueTest, PopFromMinHeap) {
    PriorityQueue pq(false);
    pq.push(10);
    pq.push(5);
    pq.push(20);

    pq.pop();
    EXPECT_EQ(pq.top(), 10);
    EXPECT_EQ(pq.size(), 2);
}

TEST(PriorityQueueTest, PopOnEmptyQueueThrows) {
    PriorityQueue pq;
    EXPECT_THROW(pq.pop(), std::out_of_range);
}

// ТЕСТЫ МЕТОДА top()

TEST(PriorityQueueTest, TopReturnsMaxInMaxHeap) {
    PriorityQueue pq;
    pq.push(10);
    pq.push(5);
    pq.push(20);

    EXPECT_EQ(pq.top(), 20);
}

TEST(PriorityQueueTest, TopReturnsMinInMinHeap) {
    PriorityQueue pq(false);
    pq.push(10);
    pq.push(5);
    pq.push(20);

    EXPECT_EQ(pq.top(), 5);
}

TEST(PriorityQueueTest, TopOnEmptyQueueThrows) {
    PriorityQueue pq;
    EXPECT_THROW(pq.top(), std::out_of_range);
}

// ТЕСТЫ МЕТОДОВ empty(), size(), clear(), reserve()

TEST(PriorityQueueTest, EmptyReturnsTrueForEmptyQueue) {
    PriorityQueue pq;
    EXPECT_TRUE(pq.empty());
}

TEST(PriorityQueueTest, EmptyReturnsFalseForNonEmptyQueue) {
    PriorityQueue pq;
    pq.push(10);
    EXPECT_FALSE(pq.empty());
}

TEST(PriorityQueueTest, SizeReturnsCorrectCount) {
    PriorityQueue pq;
    EXPECT_EQ(pq.size(), 0);

    pq.push(10);
    EXPECT_EQ(pq.size(), 1);

    pq.push(20);
    EXPECT_EQ(pq.size(), 2);
}

TEST(PriorityQueueTest, ClearEmptiesQueue) {
    PriorityQueue pq;
    pq.push(10);
    pq.push(20);
    pq.push(30);

    pq.clear();
    EXPECT_TRUE(pq.empty());
    EXPECT_EQ(pq.size(), 0);
}

TEST(PriorityQueueTest, ClearOnAlreadyEmptyQueue) {
    PriorityQueue pq;
    pq.clear();
    pq.clear();
    EXPECT_TRUE(pq.empty());
    EXPECT_EQ(pq.size(), 0);
}

TEST(PriorityQueueTest, ReserveDoesNotCrash) {
    PriorityQueue pq;
    pq.reserve(100);
    EXPECT_TRUE(pq.empty());
}

TEST(PriorityQueueTest, ReserveZero) {
    PriorityQueue pq;
    pq.reserve(0);
    EXPECT_TRUE(pq.empty());
    EXPECT_EQ(pq.size(), 0);
}

// ТЕСТЫ МЕТОДА is_max_heap()

TEST(PriorityQueueTest, IsMaxHeapReturnsTrueForMaxHeap) {
    PriorityQueue pq;
    EXPECT_TRUE(pq.is_max_heap());
}

TEST(PriorityQueueTest, IsMaxHeapReturnsFalseForMinHeap) {
    PriorityQueue pq(false);
    EXPECT_FALSE(pq.is_max_heap());
}

// ТЕСТЫ ОПЕРАТОРОВ == и !=

TEST(PriorityQueueTest, EqualQueuesCompareEqual) {
    PriorityQueue pq1;
    PriorityQueue pq2;

    pq1.push(10);
    pq1.push(20);

    pq2.push(20);
    pq2.push(10);

    EXPECT_EQ(pq1, pq2);
}

TEST(PriorityQueueTest, DifferentQueuesCompareNotEqual) {
    PriorityQueue pq1;
    PriorityQueue pq2;

    pq1.push(10);
    pq2.push(20);

    EXPECT_NE(pq1, pq2);
}

TEST(PriorityQueueTest, QueuesWithDifferentModesNotEqual) {
    PriorityQueue pq1;
    PriorityQueue pq2(false);

    pq1.push(10);
    pq2.push(10);

    EXPECT_NE(pq1, pq2);
}

// ТЕСТЫ ОПЕРАТОРА <<

TEST(PriorityQueueTest, OutputStreamOperator) {
    PriorityQueue pq;
    pq.push(5);
    pq.push(10);
    pq.push(3);

    std::ostringstream oss;
    oss << pq;

    std::string output = oss.str();
    EXPECT_FALSE(output.empty());
    EXPECT_NE(output.find("["), std::string::npos);
    EXPECT_NE(output.find("]"), std::string::npos);
}

TEST(PriorityQueueTest, OutputStreamOperatorForEmptyQueue) {
    PriorityQueue pq;

    std::ostringstream oss;
    oss << pq;

    EXPECT_EQ(oss.str(), "[]");
}

// ТЕСТЫ КОНСТРУКТОРА КОПИРОВАНИЯ

TEST(PriorityQueueTest, CopyConstructorCreatesExactCopy) {
    PriorityQueue pq1;
    pq1.push(10);
    pq1.push(20);
    pq1.push(30);

    PriorityQueue pq2(pq1);

    EXPECT_EQ(pq1, pq2);
    EXPECT_EQ(pq2.size(), 3);
    EXPECT_EQ(pq2.top(), 30);
}

TEST(PriorityQueueTest, CopyConstructorOnEmptyQueue) {
    PriorityQueue empty;
    PriorityQueue copy(empty);

    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(copy.size(), 0);
    EXPECT_EQ(empty, copy);
}

// ТЕСТЫ КОНСТРУКТОРА ПЕРЕМЕЩЕНИЯ

TEST(PriorityQueueTest, MoveConstructorMovesData) {
    PriorityQueue pq1;
    pq1.push(10);
    pq1.push(20);

    PriorityQueue pq2(std::move(pq1));

    EXPECT_EQ(pq2.size(), 2);
    EXPECT_EQ(pq2.top(), 20);
    EXPECT_TRUE(pq1.empty());
}

TEST(PriorityQueueTest, MoveConstructorOnEmptyQueue) {
    PriorityQueue empty;
    PriorityQueue moved(std::move(empty));

    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(empty.empty());
}

// ТЕСТЫ ОПЕРАТОРА ПРИСВАИВАНИЯ КОПИРОВАНИЕМ

TEST(PriorityQueueTest, CopyAssignmentCreatesExactCopy) {
    PriorityQueue pq1;
    pq1.push(10);
    pq1.push(20);

    PriorityQueue pq2;
    pq2 = pq1;

    EXPECT_EQ(pq1, pq2);
    EXPECT_EQ(pq2.size(), 2);
}

TEST(PriorityQueueTest, SelfAssignmentDoesNotBreak) {
    PriorityQueue pq;
    pq.push(10);
    pq.push(20);

    pq = pq;

    EXPECT_EQ(pq.size(), 2);
    EXPECT_EQ(pq.top(), 20);
}

// ТЕСТЫ ОПЕРАТОРА ПРИСВАИВАНИЯ ПЕРЕМЕЩЕНИЕМ

TEST(PriorityQueueTest, MoveAssignmentMovesData) {
    PriorityQueue pq1;
    pq1.push(10);
    pq1.push(20);

    PriorityQueue pq2;
    pq2 = std::move(pq1);

    EXPECT_EQ(pq2.size(), 2);
    EXPECT_EQ(pq2.top(), 20);
    EXPECT_TRUE(pq1.empty());
}

// ТЕСТЫ ДЕСТРУКТОРА

TEST(PriorityQueueTest, DestructorFreesMemory) {
    {
        PriorityQueue pq;
        pq.push(10);
        pq.push(20);
        pq.push(30);
    }

    SUCCEED();
}

// КОМПЛЕКСНЫЕ ТЕСТЫ

TEST(PriorityQueueTest, SequenceOfPushAndPop) {
    PriorityQueue pq;

    pq.push(5);
    pq.push(15);
    pq.push(10);
    pq.push(20);

    EXPECT_EQ(pq.top(), 20);
    pq.pop();

    EXPECT_EQ(pq.top(), 15);
    pq.pop();

    EXPECT_EQ(pq.top(), 10);
    pq.pop();

    EXPECT_EQ(pq.top(), 5);
    pq.pop();

    EXPECT_TRUE(pq.empty());
}

TEST(PriorityQueueTest, WorksWithNegativeNumbers) {
    PriorityQueue pq;
    pq.push(-5);
    pq.push(-1);
    pq.push(-10);

    EXPECT_EQ(pq.top(), -1);
}

TEST(PriorityQueueTest, MinHeapWithNegativeNumbers) {
    PriorityQueue pq(false);
    pq.push(-5);
    pq.push(-1);
    pq.push(-10);

    EXPECT_EQ(pq.top(), -10);
}
