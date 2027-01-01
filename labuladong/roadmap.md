[TOC]

### 复习范围

1. 复杂度分析（各个数据结构和算法，比如不同图的数据结构如 adjacency list 等，树，排序，priority queue），adjacency list 不仅可以用 std::vector<std::vector<int>> graph; 构建，如果数据比较稀疏也可以用 std::unordered_map<int, std::vector<int>> graph; 构建
2. 各个解题方法的模板
3. 树和图的关系
4. priority_queue 的使用，尤其是 cmp 的比大小
5. sweep line 的数据结构如何选型

### [303. Range Sum Query - Immutable](https://leetcode.com/problems/range-sum-query-immutable/)

```cpp
class NumArray {
public:
    std::vector<int> preSum;

    NumArray(vector<int>& nums) {
        // edge case
        if (nums.empty()) return;

        preSum.resize(nums.size());
        preSum[0] = nums[0];
        for (int i = 1; i < nums.size(); ++i) {
            preSum[i] = preSum[i - 1] + nums[i];
        }
    }
    
    int sumRange(int left, int right) {
        // edge case
        if (left < 0 || right < 0 || left > right) return 0;

        if (left == 0) return preSum[right];
        else return preSum[right] - preSum[left - 1];
    }
};

/**
 * Your NumArray object will be instantiated and called as such:
 * NumArray* obj = new NumArray(nums);
 * int param_1 = obj->sumRange(left,right);
 */
```

```cpp
class NumArray {
public:
    std::vector<int> preSum;

    NumArray(vector<int>& nums) {
        // edge case
        if (nums.empty()) return;

        preSum.resize(nums.size() + 1, 0);
        for (int i = 0; i < nums.size(); ++i) {
            preSum[i + 1] = preSum[i] + nums[i];
        }
    }
    
    int sumRange(int left, int right) {
        // edge case
        if (left < 0 || right < 0 || left > right) return 0;

        return preSum[right + 1] - preSum[left];
    }
};

/**
 * Your NumArray object will be instantiated and called as such:
 * NumArray* obj = new NumArray(nums);
 * int param_1 = obj->sumRange(left,right);
 */
```

### [304. Range Sum Query 2D - Immutable](https://leetcode.com/problems/range-sum-query-2d-immutable/)

```cpp
class NumMatrix {
public:
    std::vector<std::vector<int>> preSum;

    NumMatrix(vector<vector<int>>& matrix) {
        /*
        // edge case
        if (matrix.empty() || matrix[0].empty()) {
            preSum.clear();
            return;
        }

        preSum.resize(matrix.size());
        preSum[0].resize(matrix[0].size());
        preSum[0][0] = matrix[0][0];

        for (int i = 1; i != matrix.size(); ++i) {
            preSum[i][0] = matrix[i][0] + preSum[i - 1][0];
        }

        for (int j = 1; j != matrix[0].size(); ++j) {
            preSum[0][j] = matrix[0][j] + preSum[0][j - 1];
        }

        for (int i = 1; i != matrix.size(); ++i) {
            for (int j = 1; j != matrix[0].size(); ++j) {
                preSum[i][j] = matrix[i][j] + preSum[i - 1][j] + preSum[i][j - 1] - preSum[i - 1][j - 1];
            }
        }
        */

        // edge size
        int m = matrix.size(), n = matrix[0].size();
        if (m == 0 || n == 0) return;
        preSum.resize(m + 1, std::vector<int>(n + 1, 0));
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                preSum[i][j] = preSum[i-1][j] + preSum[i][j-1] + matrix[i - 1][j - 1] - preSum[i-1][j-1];
            }
        }
    }
    
    int sumRegion(int row1, int col1, int row2, int col2) {
        // edge case
        if (row1 < 0 || row1 >= preSum.size()
            || col1 < 0 || col1 >= preSum[0].size()
            || row2 < 0 || row2 >= preSum.size()
            || col2 < 0 || col2 >= preSum[0].size()) {
            return 0;
        }

        return preSum[row2 + 1][col2 + 1] - preSum[row1][col2 + 1] - preSum[row2 + 1][col1] + preSum[row1][col1];
    }
};

/**
 * Your NumMatrix object will be instantiated and called as such:
 * NumMatrix* obj = new NumMatrix(matrix);
 * int param_1 = obj->sumRegion(row1,col1,row2,col2);
 */
```

### [724. Find Pivot Index](https://leetcode.com/problems/find-pivot-index/)

```cpp
class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        // edge case
        if (nums.empty()) return -1;

        std::vector<int> preSumFromLeft;
        std::vector<int> preSumFromRight;
        preSumFromLeft.resize(nums.size(), 0);
        preSumFromRight.resize(nums.size(), 0);

        preSumFromLeft[0] = nums[0];
        for (int i = 1; i != nums.size(); ++i) {
            preSumFromLeft[i] = nums[i] + preSumFromLeft[i - 1];
        }

        preSumFromRight[nums.size() - 1] = nums[nums.size() - 1];
        if (nums.size() >= 2) {
            for (int i = nums.size() - 2; i != -1; --i) {
                preSumFromRight[i] = nums[i] + preSumFromRight[i + 1];
            }
        }

        for (int i = 0; i != nums.size(); ++i) {
            if (preSumFromLeft[i] == preSumFromRight[i]) return i;
        }

        return -1;
    }
};
```

### [238. Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/)

```cpp
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        // edge case
        if (nums.empty()) return {};

        int productOfAll = 1;

        int countOf0 = 0;
        for (const auto& num : nums) {
            if (num == 0) ++countOf0;
            else productOfAll *= num;
        }

        std::vector<int> res;

        for (const auto& num : nums) {
            if (countOf0 > 1) { 
                res.push_back(0);
            } else if (countOf0 == 1) {
                if (num == 0) {
                    res.push_back(productOfAll);
                } else {
                    res.push_back(0);
                }
            } else {
                res.push_back(productOfAll / num);
            }
        }

        return res;
    }
};
```

### [525. Contiguous Array](https://leetcode.com/problems/contiguous-array)

```cpp
class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        int res = 0;
        std::vector<int> preSum;
        preSum.resize(nums.size());
        std::unordered_map<int, int> umap; // key: sum, value: index
        umap[0] = -1;

        for (int i = 0; i != nums.size(); ++i) {
            if (nums[i] == 0) nums[i] = -1;

            if (i == 0) {
                preSum[i] = nums[i];
            } else {
                preSum[i] = preSum[i - 1] + nums[i];
            }

            if (umap.count(preSum[i])) {
                int distance = i - umap[preSum[i]];
                res = std::max(distance, res);
            } else {
                umap[preSum[i]] = i;
            }
        }

        return res;
    }
};
```

### [370. Range Addition](https://leetcode.com/problems/range-addition/)

#### tag - 差分数组没咋看，需要再次复习

```cpp
class Solution {
public:
    vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
        // edge case
        if (length <= 0) return {};

        std::vector<int> diff;
        diff.resize(length, 0);

        for (const auto& update : updates) {
            int startIdx = update[0];
            int endIdx = update[1];
            int inc = update[2];

            diff[startIdx] += inc;
            if (endIdx + 1 < diff.size()) diff[endIdx + 1] -= inc;
        }

        std::vector<int> res;
        res.resize(diff.size(), 0);
        res[0] = diff[0];
        for (int i = 1; i != diff.size(); ++i) {
            res[i] = res[i - 1] + diff[i];
        }

        return res;
    }
};

/*
array: [2, 0, 1, 3, 1]
diff: [2, -2, 1, 2, -2]

update: [1, 3, 2]
array: [2, 2, 3, 5, 1]
diff: [2, 0, 1, 2, -4]

diff[startIdx] += inc;
diff[endIdx + 1] -= inc;

array[0] = diff[0];
array[1] = diff[0] + diff[1] = array[0] + diff[1];
array[2] = diff[0] + diff[1] + diff[2] = array[1] + diff[2];
array[i] = array[i - 1] + diff[i];
*/
```

### [1109. Corporate Flight Bookings](https://leetcode.com/problems/corporate-flight-bookings)

```cpp
class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        // edge case
        if (n <= 0) return {};

        std::vector<int> diff;
        diff.resize(n, 0);

        for (const auto& booking : bookings) {
            int startIdx = booking[0];
            int endIdx = booking[1];
            int inc = booking[2];

            if (startIdx - 1 >= 0 && startIdx - 1 < diff.size()) diff[startIdx - 1] += inc;
            if (endIdx >= 0 && endIdx < diff.size()) diff[endIdx] -= inc;
        }

        std::vector<int> res;
        res.resize(diff.size(), 0);
        res[0] = diff[0];
        for (int i = 1; i != diff.size(); ++i) {
            res[i] = res[i - 1] + diff[i];
        }

        return res;
    }
};
```

### [1094. Car Pooling](https://leetcode.com/problems/car-pooling/)

```cpp
class Solution {
public:
    const static int MAX_DISTANCE = 1001;

    bool carPooling(vector<vector<int>>& trips, int capacity) {
        // edge case
        if (capacity <= 0) return false;

        std::vector<int> diff;
        diff.resize(MAX_DISTANCE, 0);

        for (const auto& trip : trips) {
            int numPassengers = trip[0];
            int startIdx = trip[1];
            int endIdx = trip[2];

            if (startIdx >= 0 && startIdx < diff.size()) diff[startIdx] += numPassengers;
            if (endIdx >= 0 && endIdx < diff.size()) diff[endIdx] -= numPassengers;
        }

        std::vector<int> road;
        road.resize(diff.size(), 0);
        road[0] = diff[0];
        int maxNumPassengers = road[0];
        for (int i = 1; i != diff.size(); ++i) {
            road[i] = road[i - 1] + diff[i];
            maxNumPassengers = std::max(maxNumPassengers, road[i]);
        }

        return capacity >= maxNumPassengers;
    }
};

/*
trips = [[2,1,5],[3,3,7]]

tripo road: [0, 0, 0, 0, 0, 0, 0, 0]
trip0 road: [0, 2, 2, 2, 2, 0, 0, 0]
trip1 road: [0, 2, 2, 5, 5, 3, 3, 0]

trips = [[9,0,1],[3,3,7]]

tripo road: [0, 0, 0, 0, 0, 0, 0, 0]
trip0 road: [9, 0, 0, 0, 0, 0, 0, 0]
trip1 road: [9, 0, 0, 3, 3, 3, 3, 0]

check if capacity >= max value of tripn road
*/
```

### [48. Rotate Image](https://leetcode.com/problems/rotate-image/)

```cpp
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        // edge case
        if (matrix.empty() 
            || matrix[0].empty() 
            || matrix.size() != matrix[0].size()) return;

        // 1. update by diagonal
        for (int i = 0; i != matrix.size() - 1; ++i) {
            for (int j = i + 1; j != matrix.size(); ++j) {
                std::swap(matrix[i][j], matrix[j][i]);
            }
        }

        // 2. reverse every row
        for (auto& row : matrix) {
            std::reverse(row.begin(), row.end());
        }
    }
};

/*
origin:
[1, 2, 3]
[4, 5, 6]
[7, 8, 9]

update by diagonal:
[1, 4, 7]
[2, 5, 8]
[3, 6, 9]

reverse every row:
[7, 4, 1]
[8, 5, 2]
[9, 6, 3]
*/
```

### [54. Spiral Matrix](https://leetcode.com/problems/spiral-matrix/)

```cpp
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return {};

        int m = matrix.size(), n = matrix[0].size();
        int upperBound = 0, lowerBound = m - 1;
        int leftBound = 0, rightBound = n - 1;
        vector<int> res;

        while (res.size() < m * n) {
            if (upperBound <= lowerBound) {
                for (int j = leftBound; j <= rightBound; ++j) {
                    res.push_back(matrix[upperBound][j]);
                }
                ++upperBound;
            }

            if (leftBound <= rightBound) {
                for (int i = upperBound; i <= lowerBound; ++i) {
                    res.push_back(matrix[i][rightBound]);
                }
                rightBound--;
            }
            
            if (upperBound <= lowerBound) {
                for (int j = rightBound; j >= leftBound; --j) {
                    res.push_back(matrix[lowerBound][j]);
                }
                lowerBound--;
            }
            
            if (leftBound <= rightBound) {
                for (int i = lowerBound; i >= upperBound; --i) {
                    res.push_back(matrix[i][leftBound]);
                }
                leftBound++;
            }
        }

        return res;
    }
};
```

### [622. Design Circular Queue](https://leetcode.com/problems/design-circular-queue/)

```cpp
class MyCircularQueue {
public:
    // [start, end)
    int start = 0;
    int end = 0;
    int count = 0;
    std::vector<int> buffer;

    MyCircularQueue(int k) {
        buffer.resize(k, 0);
    }
    
    bool enQueue(int value) {
        if (isFull()) return false;

        buffer[end] = value;
        end = (end + 1) % buffer.size();
        ++count;
        return true;
    }
    
    bool deQueue() {
        if (isEmpty()) return false;

        start = (start + 1) % buffer.size();
        --count;
        return true;
    }
    
    int Front() {
        if (isEmpty()) return -1;

        return buffer[start];
    }
    
    int Rear() {
        if (isEmpty()) return -1;

        return buffer[(end - 1 + buffer.size()) % buffer.size()];
    }
    
    bool isEmpty() {
        return count == 0;
    }
    
    bool isFull() {
        return count == buffer.size();
    }
};

/*
normal array: [2, 3, 0, 0, 0, 1]
start: 5
end: 2
count: 3

empty array: [0, 0, 0, 0, 0, 0]
start: 5
end: 5
count: 0

full array: [2, 3, 4, 5, 6, 1]
start: 5
end: 5
count: 6
*/

/**
 * Your MyCircularQueue object will be instantiated and called as such:
 * MyCircularQueue* obj = new MyCircularQueue(k);
 * bool param_1 = obj->enQueue(value);
 * bool param_2 = obj->deQueue();
 * int param_3 = obj->Front();
 * int param_4 = obj->Rear();
 * bool param_5 = obj->isEmpty();
 * bool param_6 = obj->isFull();
 */
```

### [641. Design Circular Deque](https://leetcode.com/problems/design-circular-deque/)

```cpp
class MyCircularDeque {
public:
    // [start, end)
    int start = 0;
    int end = 0;
    int count = 0;
    std::vector<int> buffer;

    MyCircularDeque(int k) {
        buffer.resize(k, 0);
    }
    
    bool insertFront(int value) {
        if (isFull()) return false;

        start = (start - 1 + buffer.size()) % buffer.size();
        buffer[start] = value;
        ++count;
        return true;
    }
    
    bool insertLast(int value) {
        if (isFull()) return false;

        buffer[end] = value;
        end = (end + 1) % buffer.size();
        ++count;
        return true;
    }
    
    bool deleteFront() {
        if (isEmpty()) return false;

        start = (start + 1) % buffer.size();
        --count;
        return true;
    }
    
    bool deleteLast() {
        if (isEmpty()) return false;

        end = (end - 1 + buffer.size()) % buffer.size();
        --count;
        return true;
    }
    
    int getFront() {
        if (isEmpty()) return -1;

        return buffer[start];
    }
    
    int getRear() {
        if (isEmpty()) return -1;

        return buffer[(end - 1 + buffer.size()) % buffer.size()];
    }
    
    bool isEmpty() {
        return count == 0;
    }
    
    bool isFull() {
        return count == buffer.size();
    }
};

/**
 * Your MyCircularDeque object will be instantiated and called as such:
 * MyCircularDeque* obj = new MyCircularDeque(k);
 * bool param_1 = obj->insertFront(value);
 * bool param_2 = obj->insertLast(value);
 * bool param_3 = obj->deleteFront();
 * bool param_4 = obj->deleteLast();
 * int param_5 = obj->getFront();
 * int param_6 = obj->getRear();
 * bool param_7 = obj->isEmpty();
 * bool param_8 = obj->isFull();
 */
```

### [71. Simplify Path](https://leetcode.com/problems/simplify-path/)

```cpp
class Solution {
public:
    string simplifyPath(string path) {
        // edge case
        if (path.empty()) return "";

        std::vector<std::string> stk;
        std::istringstream iss(path);
        std::string token;

        while (std::getline(iss, token, '/')) {
            if (token == "." || token == "") {
                continue;
            } else if (token == "..") {
                if (!stk.empty()) stk.pop_back();
            } else {
                stk.push_back(token);
            }
        }

        std::string res;
        for (const auto& dir : stk) {
            res.append("/").append(dir);
        }

        return res.empty() ? "/" : res;
    }
};
```

### [225. Implement Stack using Queues](https://leetcode.com/problems/implement-stack-using-queues/)

#### tag - 难，得多背背

```cpp
class MyStack {
private:
    std::queue<int> mainQueue;
    std::queue<int> tmpQueue;

public:
    MyStack() {
        
    }
    
    void push(int x) {
        tmpQueue.push(x);
        while (!mainQueue.empty()) {
            tmpQueue.push(mainQueue.front());
            mainQueue.pop();
        }

        std::swap(tmpQueue, mainQueue);
    }
    
    int pop() {
        auto res = top();
        mainQueue.pop();
        return res;
    }
    
    int top() {
        return mainQueue.front();
    }
    
    bool empty() {
        return mainQueue.empty() && tmpQueue.empty();
    }
};

/*
main queue: []
tmp queue: []

push 1
main queue: []
tmp queue: [1]
redirect
main queue: []
tmp queue: [1]
switch
main queue: [1]
tmp queue: []

push 2
main queue: [1]
tmp queue: [2]
redirect
main queue: []
tmp queue: [2, 1]
switch
main queue: [2, 1]
tmp queue: []

push 2
main queue: [2, 1]
tmp queue: [3]
redirect
main queue: []
tmp queue: [3, 2, 1]
switch
main queue: [3, 2, 1]
tmp queue: []
*/

/**
 * Your MyStack object will be instantiated and called as such:
 * MyStack* obj = new MyStack();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->top();
 * bool param_4 = obj->empty();
 */
```

### [496. Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/)

#### tag - 难，单调栈的模板还得多理解理解

#### 从右往左遍历 nums2

```cpp
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        // edge case
        if (nums1.empty() || nums2.empty()) return {};

        std::unordered_map<int, int> umap; // key: num, value: the greater num
        std::stack<int> stk;
        for (int i = nums2.size() - 1; i >= 0; --i) {
            while (!stk.empty() && stk.top() <= nums2[i]) {
                stk.pop();
            }

            umap[nums2[i]] = stk.empty() ? -1 : stk.top();
            stk.push(nums2[i]);
        }

        std::vector<int> res;
        for (const auto& num : nums1) {
            res.push_back(umap.count(num) ? umap[num] : -1);
        }

        return res;
    }
};

/*
nums1: [5, 3, 7]
nums2: [2, 4, 3, 6, 5, 7]
res: [7, 6, -1]

first step: calculate every next greater element in nums2 solely

stack: [7], umap: {{7, -1}}
stack: [7, 5], umap: {{7, -1}, {5, 7}}
stack: [7, 6], umap: {{7, -1}, {5, 7}, {6, 7}}
stack: [7, 6, 3], umap: {{7, -1}, {5, 7}, {6, 7}, {3, 6}}
stack: [7, 6, 4], umap: {{7, -1}, {5, 7}, {6, 7}, {3, 6}, {4, 6}}
stack: [7, 6, 4, 2], umap: {{7, -1}, {5, 7}, {6, 7}, {3, 6}, {4, 6}, {2, 4}}
*/
```

#### 从左往右遍历 nums2

```cpp
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        // edge case
        if (nums1.empty() || nums2.empty()) return {};

        std::unordered_map<int, int> umap; // key: num, value: the greater num
        std::stack<int> stk;

        for (int i = 0; i < nums2.size(); ++i) {
            while (!stk.empty() && nums2[i] > nums2[stk.top()]) {
                auto prev = stk.top();
                stk.pop();

                umap[nums2[prev]] = nums2[i];
            }

            stk.push(i);
        }
        
        std::vector<int> res(nums1.size(), -1);

        for (int i = 0; i < nums1.size(); ++i) {
            if (umap.count(nums1[i])) {
                res[i] = umap.at(nums1[i]);
            }
        }

        return res;
    }
};

/*
time complexity: O(m + n) = O(m), where m is nums2.size(), n is nums1.size()
space complexity: O(m)
*/
```

### [739. Daily Temperatures](https://leetcode.com/problems/daily-temperatures/)

#### tag - 难理解，正着遍历和倒着遍历都要理解

#### 倒着遍历

```cpp
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // edge case
        if (temperatures.empty()) return {};

        std::vector<int> res(temperatures.size(), 0);
        std::stack<int> stk; // index
        for (int i = temperatures.size() - 1; i >= 0; --i) {
            while (!stk.empty() && temperatures[stk.top()] <= temperatures[i]) {
                stk.pop();
            }

            res[i] = stk.empty() ? 0 : stk.top() - i;
            stk.push(i);
        }

        return res;
    }
};
```

#### 正着遍历

```cpp
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // edge case
        if (temperatures.empty()) return {};

        std::vector<int> res(temperatures.size(), 0);
        std::stack<int> stk; // index
        for (int i = 0; i != temperatures.size(); ++i) {
            while (!stk.empty() && temperatures[i] > temperatures[stk.top()]) {
                auto colderTempIndex = stk.top();
                res[colderTempIndex] = i - colderTempIndex;
                stk.pop();
            }

            stk.push(i);
        }

        return res;
    }
};
```

### [503. Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii)

```cpp
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        // edge case
        if (nums.empty()) return {};

        std::vector<int> res(nums.size(), -1);
        std::stack<int> stk; // index
        for (int i = 0; i != nums.size() * 2; ++i) {
            auto index = i % nums.size();
            while (!stk.empty() && nums[index] > nums[stk.top()]) {
                res[stk.top()] = nums[index];
                stk.pop();
            }
            stk.push(index);
        }

        return res;
    }
};

/*
the key point is traverse this array twice
*/
```

### [49. Group Anagrams](https://leetcode.com/problems/group-anagrams/)

```cpp
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // edge case
        if (strs.empty()) return {};

        std::vector<std::vector<std::string>> res;
        std::unordered_map<std::string, std::vector<std::string>> umap; // key: char frequency, value: anagrams

        for (const auto& str : strs) {
            int frequencyVec[26] = {0};
            for (const auto& ch : str) {
                ++frequencyVec[ch - 'a'];
            }
            std::string charFrequencyStr;
            charFrequencyStr.reserve(52);
            for (const auto& frequency : frequencyVec) {
                charFrequencyStr += std::to_string(frequency);
                charFrequencyStr += ";";
            }
            umap[charFrequencyStr].push_back(str);
        }

        for (auto& iter : umap) {
            res.push_back(std::move(iter.second));
        }

        return res;
    }
};

/*
option 1:
step 1: group the same length strs first
step 2: group the anagrams together

option 2:
step 1: group the anagrams together directly

option 3:
step 1: sort every str
step 2: group the anagrams together

let's do option 2 first
*/
```

### [128. Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/)

```cpp
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        std::unordered_set<int> uset(nums.begin(), nums.end());

        int res = 0;
        for (const auto& num : uset) {
            // it means num is the start of the consecutive elements sequence
            if (!uset.count(num - 1)) {
                int currentLength = 1;
                while (uset.count(num + currentLength)) {
                    ++currentLength;
                }

                res = std::max(res, currentLength);
            }
        }

        return res;
    }
};
```

### [290. Word Pattern](https://leetcode.com/problems/word-pattern/)

#### tag - 双向映射

```cpp
class Solution {
public:
    bool wordPattern(string pattern, string s) {
        // edge case
        if (pattern.empty() || s.empty()) return false;

        std::istringstream iss(s);
        std::string token;
        int i = 0;
        std::unordered_map<char, std::string> umap; // key: letter in pattern, value: unique word in s
        std::unordered_set<std::string> uset; // key: unique word in s
        while (std::getline(iss, token, ' ')) {
            if (i >= pattern.size()) return false;

            if (umap.count(pattern[i])) {
                if (umap[pattern[i]] != token) return false;
            } else {
                if (uset.count(token)) return false;
                umap[pattern[i]] = token;
                uset.insert(token);
            }

            ++i;
        }

        return i == pattern.size();
    }
};
```

### [138. Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/)

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        // edge case
        if (!head) return nullptr;

        std::unordered_map<Node*, Node*> umap; // key: old node, value: new node

        auto cur = head;
        while (cur) {
            umap[cur] = new Node(cur->val);
            cur = cur->next;
        }

        for (const auto& [oldNode, newNode] : umap) {
            if (oldNode->next) newNode->next = umap[oldNode->next];
            if (oldNode->random) newNode->random = umap[oldNode->random];
        }

        return umap[head];
    }
};

/*
1. map the new nodes and old nodes first
2. make every pointer point to the right node
*/
```

### [169. Majority Element](https://leetcode.com/problems/majority-element/)

#### tag - Boyer-Moore 投票算法

```cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        int candidate = 0;
        int count = 0;

        for (const auto& num : nums) {
            if (count == 0) {
                candidate = num;
            }

            count += (num == candidate ? 1 : -1);
        }

        return candidate;
    }
};

/*
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        std::unordered_map<int, int> umap; // key: num, value: frequency

        for (const auto& num : nums) {
            ++umap[num];
            if (umap[num] > (nums.size() / 2)) return num;
        }

        return 0;
    }
};
*/
```

### [155. Min Stack](https://leetcode.com/problems/min-stack/)

```cpp
class MinStack {
private:
    std::stack<int> stk;
    std::stack<int> minStk;

public:
    MinStack() {
        
    }
    
    void push(int val) {
        stk.push(val);
        
        if (minStk.empty() || val <= minStk.top()) {
            minStk.push(val);
        }
    }
    
    void pop() {
        if (stk.top() == minStk.top()) {
            minStk.pop();
        }
        stk.pop();
    }
    
    int top() {
        if (stk.empty()) return -1;
        return stk.top();
    }
    
    int getMin() {
        if (minStk.empty()) return -1;
        return minStk.top();
    }
};

/**
 * Your MinStack object will be instantiated and called as such:
 * MinStack* obj = new MinStack();
 * obj->push(val);
 * obj->pop();
 * int param_3 = obj->top();
 * int param_4 = obj->getMin();
 */
```

### [729. My Calendar I](https://leetcode.com/problems/my-calendar-i/)

```cpp
class MyCalendar {
private:
    std::vector<std::pair<int, int>> events;

public:
    MyCalendar() {
        
    }
    
    bool book(int startTime, int endTime) {
        for (const auto& event : events) {
            if (!(endTime <= event.first || startTime >= event.second)) return false;
        }

        events.push_back({startTime, endTime});
        return true;
    }
};

/**
 * Your MyCalendar object will be instantiated and called as such:
 * MyCalendar* obj = new MyCalendar();
 * bool param_1 = obj->book(startTime,endTime);
 */

 /*
 option 1: make a fixed array, initial it with all 0; if book a event, change the relative elements to 1, but the range of start and end are too wide, so it's not a good solution

 option 2: just use std::pair, check if every start and end is in the pair
 */
```

### [950. Reveal Cards In Increasing Order](https://leetcode.com/problems/reveal-cards-in-increasing-order/)

```cpp
class Solution {
public:
    vector<int> deckRevealedIncreasing(vector<int>& deck) {
        // edge case
        if (deck.empty()) return {};

        std::sort(deck.rbegin(), deck.rend());

        std::deque<int> dq;

        for (const auto& num : deck) {
            if (!dq.empty()) {
                auto tmp = dq.back();
                dq.pop_back();
                dq.push_front(tmp);
            }
            dq.push_front(num);
        }

        return std::vector(dq.begin(), dq.end());
    }
};

/*
reverse simulation
*/
```

### [1700. Number of Students Unable to Eat Lunch](https://leetcode.com/problems/number-of-students-unable-to-eat-lunch/)

```cpp
class Solution {
public:
    int countStudents(vector<int>& students, vector<int>& sandwiches) {
        // edge case
        if (students.empty() || sandwiches.empty()) return -1;

        int count0 = 0;
        int count1 = 0;

        for (const auto& s : students) {
            if (s == 0) ++count0;
            else ++count1;
        }

        for (const auto& sandwich : sandwiches) {
            if (sandwich == 0) {
                if (count0 == 0) break;
                --count0;
            } else {
                if (count1 == 0) break;
                --count1;
            }
        }

        return count0 + count1;
    }
};

/*
Instead of simulating the queue rotation, we can count how many students prefer each type.
Once we encounter a sandwich that no one prefers, the process must stop.
*/
```

### [76. Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)

#### tag - 好题，适合练滑动窗口模板

```cpp
class Solution {
public:
    string minWindow(string s, string t) {
        // edge case
        if (s.empty() || t.empty()) return "";

        std::unordered_map<char, int> need; // key: char, value: frequency of a char
        std::unordered_map<char, int> window;
        for (const auto ch : t) {
            ++need[ch];
        }

        // [left, right)
        int left = 0;
        int right = 0;
        int valid = 0;
        std::pair<int, int> res = {0, INT_MAX}; // first: left, second: right
        while (right < s.size()) {
            auto rch = s[right];
            ++right;

            if (need.count(rch)) {
                ++window[rch];
                if (window[rch] == need[rch]) {
                    ++valid;
                }
            }

            while (valid == need.size()) {
                if (right - left < res.second - res.first) res = {left, right};

                auto lch = s[left];
                ++left;

                if (need.count(lch)) {
                    if (window[lch] == need[lch]) {
                        --valid;
                    }
                    --window[lch];
                }
            }
        }

        return res.second == INT_MAX ? "" : s.substr(res.first, res.second - res.first);
    }
};

/*
Step 1: expand the window by moving right pointer, keep expanding until the window satisfies the condition
Step 2: shrink the window by moving left pointer, once the window is valid, try to minimize it, keep shrinking until it becomes invalid again
*/
```

### [567. Permutation in String](https://leetcode.com/problems/permutation-in-string/)

#### tag - 好题，注意由于是定长字符串，所以收缩滑动窗口的条件 if (right - left == s1.size())

```cpp
class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        // edge case
        if (s1.empty() || s2.empty() || s1.size() > s2.size()) return false;

        std::unordered_map<char, int> need; // key: char, value: frequency of a char
        std::unordered_map<char, int> window;

        for (const auto ch : s1) {
            ++need[ch];
        }

        // [left, right)
        int left = 0;
        int right = 0;
        int valid = 0;

        while (right < s2.size()) {
            auto rch = s2[right];
            ++right;

            if (need.count(rch)) {
                ++window[rch];
                if (window[rch] == need[rch]) {
                    ++valid;
                }
            }

            if (right - left == s1.size()) {
                if (valid == need.size()) return true;

                auto lch = s2[left];
                ++left;

                if (need.count(lch)) {
                    if (window[lch] == need[lch]) {
                        --valid;
                    }
                    --window[lch];
                }
            }
        }

        return false;
    }
};

/*
Step 1: expand the window by moving right pointer, keep expanding until the window satisfies the condition
Step 2: shrink the window by moving left pointer, once the window is valid, try to minimize it, keep shrinking until it becomes invalid again
*/
```

### [438. Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string)

```cpp
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        // edge case
        if (s.empty() || p.empty() || s.size() < p.size()) return {};

        std::unordered_map<char, int> need; // key: char, value: frequency of a char
        std::unordered_map<char, int> window;

        for (const auto ch : p) {
            ++need[ch];
        }

        // [left, right)
        int left = 0;
        int right = 0;
        int valid = 0;
        std::vector<int> res;

        while (right < s.size()) {
            auto rch = s[right];
            ++right;

            if (need.count(rch)) {
                ++window[rch];
                if (window[rch] == need[rch]) {
                    ++valid;
                }
            }

            if (right - left == p.size()) {
                if (valid == need.size()) {
                    res.push_back(left);
                }

                auto lch = s[left];
                ++left;

                if (need.count(lch)) {
                    if (window[lch] == need[lch]) {
                        --valid;
                    }
                    --window[lch];
                }
            }
        }

        return res;
    }
};
```

### [3. Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/)

```cpp
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        // edge case
        if (s.empty()) return 0;

        std::unordered_map<char, int> window; // key: char, value: frequency of a char

        // [left, right)
        int left = 0;
        int right = 0;
        int res = 0;

        while (right < s.size()) {
            auto rch = s[right++];
            ++window[rch];
            
            while (window[rch] > 1) {
                auto lch = s[left++];
                --window[lch];
            }

            res = std::max(res, right - left);
        }

        return res;
    }
};

/*
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        // edge case
        if (s.empty()) return 0;

        std::unordered_map<char, int> window; // key: char, value: frequency of a char

        // [left, right)
        int left = 0;
        int right = 0;
        int valid = 0;
        int res = 0;

        while (right < s.size()) {
            auto rch = s[right++];

            ++window[rch];
            if (window[rch] == 1) {
                ++valid;
                res = std::max(res, valid);
            } 
            
            while (window[rch] > 1) {
                auto lch = s[left++];

                if (window[lch] == 1) {
                    --valid;
                }
                --window[lch];
            }
        }

        return res;
    }
};
*/

/*
s = "pwwkew"

left = 0, right = 1, valid = 1, res = 1
string = "p"
window = {{"p", 1}}

left = 0, right = 2, valid = 2, res = 2
string = "pw"
window = {{"p", 1}, {"w", 1}}

left = 0, right = 3, valid = 2, res = 2
string = "pww"
window = {{"p", 1}, {"w", 2}}

// start shrink
left = 1, right = 3, valid = 1, res = 2
string = "ww"
window = {{"p", 0}, {"w", 2}}

left = 2, right = 3, valid = 1, res = 2
string = "w"
window = {{"p", 0}, {"w", 1}}

// start extend
left = 2, right = 4, valid = 2, res = 2
string = "wk"
window = {{"p", 0}, {"w", 1}, {"k", 1}}

left = 2, right = 5, valid = 3, res = 3
string = "wke"
window = {{"p", 0}, {"w", 1}, {"k", 1}, {"e", 1}}

left = 2, right = 6, valid = 3, res = 3
string = "wkew"
window = {{"p", 0}, {"w", 2}, {"k", 1}, {"e", 1}}

// start shrink
left = 3, right = 6, valid = 3, res = 3
string = "kew"
window = {{"p", 0}, {"w", 1}, {"k", 1}, {"e", 1}}
*/
```

### [42. Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/)

```cpp
class Solution {
public:
    int trap(vector<int>& height) {
        // edge case
        if (height.empty() || height.size() == 1) return 0;

        int n = height.size();

        std::vector<int> maxLeftBarOfEveryBar(n, 0);
        std::vector<int> maxRightBarOfEveryBar(n, 0);

        for (int i = 1; i < n; ++i) {
            maxLeftBarOfEveryBar[i] = std::max(maxLeftBarOfEveryBar[i - 1], height[i - 1]);
        }

        for (int i = n - 2; i >= 0; --i) {
            maxRightBarOfEveryBar[i] = std::max(maxRightBarOfEveryBar[i + 1], height[i + 1]);
        }

        int res = 0;
        for (int i = 1; i < n - 1; ++i) {
            res += std::max(0, std::min(maxLeftBarOfEveryBar[i], maxRightBarOfEveryBar[i]) - height[i]);
        }

        return res;
    }
};

/*
create a memo first to avoid double loop O(n square) time complexity
*/
```

### [11. Container With Most Water](https://leetcode.com/problems/container-with-most-water/)

```cpp
class Solution {
public:
    int maxArea(vector<int>& height) {
        // edge case
        if (height.empty() || height.size() == 1) return 0;

        int res = 0;
        int left = 0;
        int right = height.size() - 1;

        while (left < right) {
            res = std::max(res, (right - left) * std::min(height[left], height[right]));

            if (height[left] <= height[right]) {
                ++left;
            } else if (height[left] > height[right]) {
                --right;
            }
        }

        return res;
    }
};

/*
two pointers
*/
```

### [80. Remove Duplicates from Sorted Array II](https://leetcode.com/problems/remove-duplicates-from-sorted-array-ii/)

#### tag - if (nums[fast] != nums[slow - 1] || nums[fast] != nums[slow - 2]) 此 if 条件需注意

```cpp
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // edge case
        if (nums.size() <= 2) return nums.size();

        int slow = 2;

        for (int fast = 2; fast < nums.size(); ++fast) {
            /*
            Incorrect approach: Comparing against nums[fast - n] fails because the elements behind fast might have already been overwritten by the slow pointer.
            [1,1,1,2,2,3], slow = 2, fast = 2
            [1,1,2,2,2,3], slow = 2, fast = 3
            [1,1,2,3,2,3], slow = 3, fast = 5
            if (nums[fast] != nums[fast - 1] || nums[fast] != nums[fast - 2]) {
                nums[slow++] = nums[fast];
            }
            */

            /*
            Correct approach: Compare the current element with the element at `slow - 2` in our newly formed valid array. If they are different, it means adding this element won't violate the "at most twice" rule.

            [1,1,1,2,2,3], slow = 2, fast = 2
            [1,1,2,2,2,3], slow = 3, fast = 3
            [1,1,2,2,2,3], slow = 4, fast = 4
            [1,1,2,2,3,3], slow = 5, fast = 5
            */
            if (nums[fast] != nums[slow - 1] || nums[fast] != nums[slow - 2]) {
                nums[slow++] = nums[fast];
            }
        }

        return slow;
    }
};

/*
slow, fast pointers
*/
```

### [125. Valid Palindrome](https://leetcode.com/problems/valid-palindrome/)

#### tag - 下一次可以用不修改字符串 s 的方法做

```cpp
class Solution {
public:
    bool isPalindrome(string s) {
        // edge case
        if (s.empty()) return true;

        // convert and prune
        int slow = 0;
        for (int fast = 0; fast < s.size(); ++fast) {
            if (std::isalnum(s[fast])) {
                if (std::isupper(s[fast])) {
                    s[slow] = std::tolower(s[fast]);
                } else {
                    s[slow] = s[fast];
                }
                ++slow;
            }
        }

        int left = 0;
        int right = slow - 1;

        while (left <= right) {
            if (s[left] != s[right]) return false;
            ++left;
            --right;
        }

        return true;
    }
};
```

### [1658. Minimum Operations to Reduce X to Zero](https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/)

#### tag - 思路很精妙，可以看下如何转换成一道 sliding window 题目

```cpp
class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        // edge case
        if (nums.empty()) return -1;

        int sum = 0;
        for (const auto num : nums) {
            sum += num;
        }

        const int target = sum - x;

        // [left, right)
        int left = 0;
        int right = 0;
        int res = INT_MAX;

        int currentSum = 0;

        while (right < nums.size()) {
            auto rightNum = nums[right];
            ++right;
            
            currentSum += rightNum;

            while (currentSum > target && left < right) {
                auto leftNum = nums[left];
                ++left;

                currentSum -= leftNum;
            }

            if (currentSum == target) {
                res = std::min(res, (int)nums.size() - (right - left));
            }
        }

        return res == INT_MAX ? -1 : res;
    }
};

/*
expand: when the sum is less than x
shrink: when the sum is greater than x
collect data: when the sum equals x (minimum)

the key operation is to calculate the sum of the whole array first, and the target (sum - x) is a classic sliding window question
*/
```

### [713. Subarray Product Less Than K](https://leetcode.com/problems/subarray-product-less-than-k/)

#### tag - 经典的“求连续子数组数量”的滑动窗口题目，如何收集结果的思路很巧妙

```cpp
class Solution {
public:
    int numSubarrayProductLessThanK(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) return 0;
        if (k <= 1) return 0;

        // [left, right)
        int left = 0;
        int right = 0;
        int res = 0;
        int product = 1;

        while (right < nums.size()) {
            // expand the window
            auto rightNum = nums[right];
            ++right;

            product *= rightNum;

            while (product >= k && left < right) {
                // shrink the window
                auto leftNum = nums[left];
                ++left;

                product /= leftNum;
            }

            // collect the results
            if (product < k) {
                res += right - left;
            }
        }

        return res;
    }
};

/*
expand: when the product of all the elements in the subarray is strictly less than k
shrink: when the product of all the elements in the subarray is strictly greater than k
collect results: when the product of all the elements in the subarray is strictly less than k
*/
```

### [412. Fizz Buzz](https://leetcode.com/problems/fizz-buzz/)

```cpp
class Solution {
public:
    vector<string> fizzBuzz(int n) {
        // edge case
        if (n <= 0) return {};

        std::vector<string> res;
        res.reserve(n);

        for (int i = 1; i <= n; ++i) {
            if (i % 15 == 0) {
                res.push_back("FizzBuzz");
            } else if (i % 3 == 0) {
                res.push_back("Fizz");
            } else if (i % 5 == 0) {
                res.push_back("Buzz");
            } else {
                res.push_back(std::to_string(i));
            }
        }

        return res;
    }
};
```

```cpp
class Solution {
public:
    vector<string> fizzBuzz(int n) {
        // edge case
        if (n <= 0) return {};

        std::vector<std::string> res;
        res.reserve(n);

        for (int i = 1; i <= n; ++i) {
            std::string str;
            if (i % 3 == 0) str += "Fizz";
            if (i % 5 == 0) str += "Buzz";

            if (!str.empty()) {
                res.push_back(std::move(str));
            } else {
                res.push_back(std::to_string(i));
            }
        }

        return res;
    }
};
```

### [12. Integer to Roman](https://leetcode.com/problems/integer-to-roman/)

#### tag - 思路好难，用找零钱的思路和贪心算法

```cpp
class Solution {
public:
    string intToRoman(int num) {
        // edge case
        if (num <= 0) return "";

        // a lookup table sorted in descending order
        std::vector<std::pair<int, std::string>> valueSymbols = {
            {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
            {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
            {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"},
            {1, "I"}
        };

        std::string res;

        for (const auto& [value, symbol] : valueSymbols) {
            if (num == 0) break;

            while (num >= value) {
                std::cout << num << " " << value << " " << symbol << std::endl;
                res += symbol;
                num -= value;
            }
        }

        return res;
    }
};
```

### [56. Merge Intervals](https://leetcode.com/problems/merge-intervals/)

#### tag - 好题

#### sorting

```cpp
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // edge case
        if (intervals.size() <= 1) {
            return intervals;
        }

        std::sort(intervals.begin(), intervals.end());

        std::vector<std::vector<int>> res;
        res.push_back(intervals[0]);

        for (int i = 1; i < intervals.size(); ++i) {
            auto& prevInterval = res.back();
            const auto& currentInterval = intervals[i];

            if (prevInterval.back() >= currentInterval.front()) {
                prevInterval = {prevInterval.front(), std::max(prevInterval.back(), currentInterval.back())};
            } else {
                res.push_back(currentInterval);
            }
        }

        return res;
    }
};
```

#### sweep line

```cpp
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // edge case
        if (intervals.size() <= 1) {
            return intervals;
        }

        std::vector<std::pair<int, int>> events;

        for (const auto& interval : intervals) {
            events.push_back({interval.front(), 1});
            events.push_back({interval.back(), -1});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second > b.second; // make sure 1 is before -1
            }

            return a.first < b.first;
        });

        std::vector<std::vector<int>> res;

        int activeMeeting = 0;
        int start = 0;

        for (const auto& [time, delta] : events) {
            if (activeMeeting == 0 && delta == 1) {
                start = time;
            }

            if (activeMeeting == 1 && delta == -1) {
                int end = time;
                res.push_back({start, end});
            }

            activeMeeting += delta;
        }

        return res;
    }
};

/*
Time Complexity: O(n * log(n))
Space Complexity: O(n)
*/
```

### [704. Binary Search](https://leetcode.com/problems/binary-search/)

```cpp
class Solution {
public:
    int search(vector<int>& nums, int target) {
        // edge case
        if (nums.empty()) return -1;

        // [left, right]
        int left = 0;
        int right = nums.size() - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) return mid;
            else if (nums[mid] > target) right = mid - 1;
            else if (nums[mid] < target) left = mid + 1;
        }

        return -1;
    }
};
```

### [875. Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/)

#### tag - 思路很难想，双指针中的 left 和 right 指的是速度，if (hours == h) { right = mid - 1; } 里的 right 赋值条件也要注意

```cpp
class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        // edge case
        if (piles.empty()) return -1;

        // left and right is the speed
        // the min speed is 1, the max speed is the max number in the array
        // [left, right]
        int left = 1;
        int right = *std::max_element(piles.begin(), piles.end());

        while (left <= right) {
            int mid = left + (right - left) / 2;
            long long hours = 0;

            for (const auto bananas : piles) {
                hours += (bananas + mid - 1) / mid; // ceil(bananas / mid)
            }

            if (hours == h) {
                right = mid - 1; // mid has been verified, need to move to mid - 1
            } else if (hours > h) { // need to be faster
                left = mid + 1;
            } else if (hours < h) { // need to be slower
                right = mid - 1;
            }
        }

        return left;
    }
};
```

### [1011. Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/)

```cpp
    class Solution {
    public:
        int shipWithinDays(vector<int>& weights, int days) {
            // edge case
            if (weights.empty()) return -1;

            // left and right is the weight capacity
            // [left, right]
            int left = *std::max_element(weights.begin(), weights.end());
            int right = std::accumulate(weights.begin(), weights.end(), 0);

            while (left <= right) {
                int mid = left + (right - left) / 2;
                int d = 1;

                int currentDayLoad = 0;
                for (const auto weight : weights) {
                    if (currentDayLoad + weight > mid) {
                        ++d;
                        currentDayLoad = weight;
                    } else {
                        currentDayLoad += weight;
                    }
                }

                if (d == days) {
                    right = mid - 1;
                } else if (d > days) { // need to be increase weight capacity
                    left = mid + 1;
                } else if (d < days) { // need to be decrease weight capacity
                    right = mid - 1;
                }
            }

            return left;
        }
    };
```

### [410. Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/)

#### tag - 总结来说，如果发现题目中存在单调关系，就可以尝试使用二分搜索的思路来解决。搞清楚单调性和二分搜索的种类，通过分析，就能够写出最终的代码

```cpp
class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) return -1;

        // left and right are largest sum
        // [left, right]
        int left = *std::max_element(nums.begin(), nums.end());
        int right = std::accumulate(nums.begin(), nums.end(), 0);

        while (left <= right) {
            int mid = left + (right - left) / 2;
            int sliceSize = 1;

            int currentSum = 0;
            for (const auto num : nums) {
                if (currentSum + num > mid) {
                    ++sliceSize;
                    currentSum = num;
                } else {
                    currentSum += num;
                }
            }

            if (sliceSize == k) {
                right = mid - 1;
            } else if (sliceSize > k) { // need to increase largest sum
                left = mid + 1;
            } else if (sliceSize < k) { // need to decrease largest sum
                right = mid - 1;
            }
        }

        return left;
    }
};
```

### [74. Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/)

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // edge case
        if (matrix.empty()) return false;

        int m = matrix.size();
        int n = matrix[0].size();
        // [left, right]
        int left = 0, right = m * n - 1;

        while(left <= right) {
            int mid = left + (right - left) / 2;
            int i = mid / n;
            int j = mid % n;
            int num = matrix[i][j];

            if(num == target)
                return true;
            else if (num < target)
                left = mid + 1;
            else if (num > target)
                right = mid - 1;
        }

        return false;
    }
};
```

### [240. Search a 2D Matrix II](https://leetcode.com/problems/search-a-2d-matrix-ii/)

#### tag - 思路有意思

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // edge case
        if (matrix.empty()) return false;

        int m = matrix.size();
        int n = matrix[0].size();

        int i = 0;
        int j = n - 1;
        while (i <= m - 1 && j >= 0) {
            int num = matrix[i][j];
            if (num == target) return true;
            else if (num > target) --j;
            else if (num < target) ++i;
        }

        return false;
    }
};

/*
starting from the top-left or bottom-right is ambiguous because both directions either strictly increase or strictly decrease
by starting at the top-right, moving left decreases the value and moving down increases it, allowing us to eliminate a row or column at each step like a binary search
*/
```

### [111. Minimum Depth of Binary Tree](https://leetcode.com/problems/minimum-depth-of-binary-tree/)

```cpp
/**
 * Definition for a binary tree node->
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int minDepth(TreeNode* root) {
        // edge case
        if (!root) return 0;

        int depth = 1;

        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            auto size = q.size();
            while (size--) {
                auto node = q.front();
                q.pop();
                if (!node->left && !node->right) return depth;
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            ++depth;
        }

        return 0;
    }
};
```

### [222. Count Complete Tree Nodes](https://leetcode.com/problems/count-complete-tree-nodes/)

#### tag - 思路得看一下

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int countNodes(TreeNode* root) {
        // base case
        if (!root) return 0;

        int leftHeight = getHeight(root->left);
        int rightHeight = getHeight(root->right);

        if (leftHeight == rightHeight) return (1 << leftHeight) + countNodes(root->right);
        else return (1 << rightHeight) + countNodes(root->left);
    }

    int getHeight(TreeNode* root) {
        int h = 0;

        while (root) {
            ++h;
            root = root->left;
        }

        return h;
    }
};

/*
If left height == right height, the left subtree is a perfect binary tree; 
otherwise, the right subtree is a perfect binary tree.
*/
```

### [102. Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/)

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<std::vector<int>> res;
        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            auto size = q.size();
            std::vector<int> nodes;
            nodes.reserve(size);

            while (size--) {
                auto node = q.front();
                q.pop();
                
                nodes.push_back(node->val);

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            
            res.push_back(nodes);
        }

        return res;
    }
};
```

### [144. Binary Tree Preorder Traversal](https://leetcode.com/problems/binary-tree-preorder-traversal/)

#### tag - iterative 思路得看一下

#### recursive

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;
        preorderTraversal(root, res);
        return res;
    }

    void preorderTraversal(TreeNode* root, std::vector<int>& res) {
        // base case
        if (!root) return;
        res.push_back(root->val);
        preorderTraversal(root->left, res);
        preorderTraversal(root->right, res);
    }
};
```

#### iterative

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;
        std::stack<TreeNode*> stk;
        stk.push(root);

        while (!stk.empty()) {
            auto node = stk.top();
            stk.pop();

            res.push_back(node->val);

            if (node->right) stk.push(node->right);
            if (node->left) stk.push(node->left);
        }

        return res;
    }
};
```

### [94. Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/)

#### tag - iterative 思路得看一下

#### recursive

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;
        inorderTraversal(root, res);
        return res;
    }

    void inorderTraversal(TreeNode* root, std::vector<int>& res) {
        // base case
        if (!root) return;

        inorderTraversal(root->left, res);
        res.push_back(root->val);
        inorderTraversal(root->right, res);
    }
};
```

#### iterative

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;
        std::stack<TreeNode*> stk;
        auto cur = root;

        while (cur || !stk.empty()) {
            if (cur) {
                stk.push(cur);
                cur = cur->left;
            } else {
                cur = stk.top();
                stk.pop();
                res.push_back(cur->val);
                cur = cur->right;
            }
        }

        return res;
    }
};
```

### [145. Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/)

#### tag - normal iterative 思路得看一下，I totally cannot understand this solution

#### recursive

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;
        postorderTraversal(root, res);
        return res;
    }

    void postorderTraversal(TreeNode* root, std::vector<int>& res) {
        // base case
        if (!root) return;

        postorderTraversal(root->left, res);
        postorderTraversal(root->right, res);
        res.push_back(root->val);
    }
};
```

#### iterative - reverse

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;
        std::stack<TreeNode*> stk;
        stk.push(root);

        while (!stk.empty()) {
            auto node = stk.top();
            stk.pop();

            res.push_back(node->val);

            if (node->left) stk.push(node->left);
            if (node->right) stk.push(node->right);
        }

        reverse(res.begin(), res.end());

        return res;
    }
};

/*
since the preorder is root -> left -> right
we can reverse the order of left and right
so the preorder will be root -> right -> left

and then reverse all array
then we will get the postorder, left -> right -> root
*/
```

#### iterative - normal

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> res;
        std::stack<TreeNode*> st;
        TreeNode* curr = root;
        TreeNode* prev = nullptr; // 记录上一个加入 res 的节点
        
        while (curr != nullptr || !st.empty()) {
            // 1. 一路向左，把路径上的节点全部压栈
            while (curr != nullptr) {
                st.push(curr);
                curr = curr->left;
            }
            
            // 2. 此时左边走到头了，查看栈顶节点（先不弹出）
            curr = st.top();
            
            // 3. 判断是否可以处理当前节点
            // 如果右子树为空，或者右子树刚刚被访问过
            if (curr->right == nullptr || curr->right == prev) {
                res.push_back(curr->val);  // 处理该节点
                st.pop();                  // 正式从栈中弹出
                prev = curr;               // 标记该节点已被处理
                curr = nullptr;            // 将 curr 设为空，强制下一轮从栈中弹节点，而不是继续向下走
            } else {
                // 4. 否则，说明右子树还没处理，转向右子树
                curr = curr->right;
            }
        }
        
        return res;
    }
};
```

### [543. Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/)

#### tag - 思路很有意思

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    int getHeight(TreeNode* root, int& res) {
        // base case
        if (!root) {
            return 0;
        }

        auto leftHeight = getHeight(root->left, res);
        auto rightHeight = getHeight(root->right, res);

        res = std::max(res, leftHeight + rightHeight);
        return std::max(leftHeight, rightHeight) + 1;
    }

public:
    int diameterOfBinaryTree(TreeNode* root) {
        // edge case
        if (!root) {
            return 0;
        }

        int res = 0;

        getHeight(root, res);

        return res;
    }
};
```

### [104. Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/)

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int maxDepth(TreeNode* root) {
        // base case
        if (!root) return 0;

        return 1 + std::max(maxDepth(root->left), maxDepth(root->right));
    }
};
```

### [226. Invert Binary Tree](https://leetcode.com/problems/invert-binary-tree/)

#### recursive

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        // base case
        if (!root) return nullptr;

        invertTree(root->left);
        invertTree(root->right);

        std::swap(root->left, root->right);

        return root;
    }
};
```

#### iterasive

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        // edge case
        if (!root) return nullptr;

        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            auto size = q.size();
            while (size--) {
                auto node = q.front();
                q.pop();

                std::swap(node->left, node->right);

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }

        return root;
    }
};
```

### [116. Populating Next Right Pointers in Each Node](https://leetcode.com/problems/populating-next-right-pointers-in-each-node/)

#### tag - 好题，我感觉这题很容易被考到，follow-up 很多，itrative normal 方法需要好好学习下

#### recursive

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        // base case
        if (!root || (!root->left && !root->right)) return root;

        root->left->next = root->right;
        if (root->next) root->right->next = root->next->left;

        root->left = connect(root->left);
        root->right = connect(root->right);

        return root;
    }
};
```

#### iterative - level

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        // edge case
        if (!root) return nullptr;

        std::queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            auto size = q.size();
            Node* prev = nullptr;
            while (size--) {
                auto node = q.front();
                q.pop();

                if (prev) prev->next = node;
                prev = node;

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }

        return root;
    }
};
```

#### iterative - normal

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        // edge case
        if (!root) return nullptr;

        auto cur = root;

        while (cur) {
            auto dummy = new Node(0);
            auto tail = dummy;

            while (cur) {
                if (cur->left) {
                    tail->next = cur->left;
                    tail = tail->next;
                }

                if (cur->right) {
                    tail->next = cur->right;
                    tail = tail->next;
                }

                cur = cur->next;
            }

            cur = dummy->next;

            delete dummy;
        }

        return root;
    }
};
```

### [117. Populating Next Right Pointers in Each Node II](https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/)

#### iterative - level

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        // edge case
        if (!root) return nullptr;

        std::queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            auto size = q.size();
            Node* prev = nullptr;
            while (size--) {
                auto node = q.front();
                q.pop();

                if (prev) prev->next = node;
                prev = node;

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }

        return root;
    }
};
```

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        // edge case
        if (!root) return nullptr;

        auto cur = root;

        while (cur) {
            auto dummy = new Node(0);
            auto tail = dummy;

            while (cur) {
                if (cur->left) {
                    tail->next = cur->left;
                    tail = tail->next;
                }

                if (cur->right) {
                    tail->next = cur->right;
                    tail = tail->next;
                }

                cur = cur->next;
            }

            cur = dummy->next;

            delete dummy;
        }

        return root;
    }
};
```

### [114. Flatten Binary Tree to Linked List](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/)

#### tag - morris method TBD, recursive - reverse 的方法很巧妙，值得研究

#### recursive

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    void flatten(TreeNode* root) {
        // base case
        if (!root) return;
        
        flatten(root->left);
        flatten(root->right);

        auto tmp = root->right;
        root->right = root->left;
        root->left = nullptr;

        auto cur = root;
        while (cur->right) {
            cur = cur->right;
        }
        cur->right = tmp;
    }
};
```

#### recursive - array

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    void flatten(TreeNode* root) {
        // edge case
        if (!root) return;
        
        std::vector<TreeNode*> nodes;
        preOrderTraverse(root, nodes);

        TreeNode* cur = root;

        for (int i = 1; i < nodes.size(); ++i) {
            cur->right = nodes[i];
            cur->left = nullptr;
            cur = cur->right;
        }
    }

    void preOrderTraverse(TreeNode* node, std::vector<TreeNode*>& nodes) {
        // base case
        if (!node) return;

        nodes.push_back(node);
        preOrderTraverse(node->left, nodes);
        preOrderTraverse(node->right, nodes);
    }
};
```

#### recursive - reverse

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    TreeNode* prev = nullptr;

public:
    void flatten(TreeNode* root) {
        // base case
        if (!root) return;

        flatten(root->right);
        flatten(root->left);

        root->right = prev;
        root->left = nullptr;
        prev = root;
    }
};

/*
root -> left -> right
becomes
right -> left -> root
*/
```

#### morris - TBD

```cpp

```

### [654. Maximum Binary Tree](https://leetcode.com/problems/maximum-binary-tree/)

#### tag - Monotonic Stack TBD

#### low performance

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* constructMaximumBinaryTree(vector<int>& nums) {
        // base case
        if (nums.empty()) {
            return nullptr;
        } else if (nums.size() == 1) {
            return new TreeNode(nums[0]);
        }

        auto maxNumIt = std::max_element(nums.begin(), nums.end());
        auto maxNum = *maxNumIt;
        int index = std::distance(nums.begin(), maxNumIt);

        vector<int> leftNums(nums.begin(), maxNumIt);
        vector<int> rightNums(maxNumIt + 1, nums.end());

        auto node = new TreeNode(maxNum);
        node->left = constructMaximumBinaryTree(leftNums);
        node->right = constructMaximumBinaryTree(rightNums);

        return node;
    }
};
```

#### high performance

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* constructMaximumBinaryTree(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return nullptr;
        } else if (nums.size() == 1) {
            return new TreeNode(nums[0]);
        }

        return build(nums, 0, nums.size() - 1);
    }

private:
    TreeNode* build(const vector<int>& nums, int left, int right) {
        // edge case
        if (left > right) {
            return nullptr;
        }

        int maxIndex = left;
        for (int i = left + 1; i <= right; ++i) {
            if (nums[i] > nums[maxIndex]) {
                maxIndex = i;
            }
        }

        TreeNode* node = new TreeNode(nums[maxIndex]);

        node->left = build(nums, left, maxIndex - 1);
        node->right = build(nums, maxIndex + 1, right);
        
        return node;
    }
};
```

#### Monotonic Stack TBD

### [105. Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        // edge case
        if (preorder.empty() || inorder.empty() || preorder.size() != inorder.size()) return nullptr;

        auto root = new TreeNode(preorder[0]);
        auto rootIt = std::find(inorder.begin(), inorder.end(), preorder[0]);

        int leftSize = std::distance(inorder.begin(), rootIt);
        // [start, end)
        vector<int> preLeft(preorder.begin() + 1, preorder.begin() + 1 + leftSize);
        vector<int> inLeft(inorder.begin(), rootIt);
        vector<int> preRight(preorder.begin() + 1 + leftSize, preorder.end());
        vector<int> inRight(rootIt + 1, inorder.end());

        root->left = buildTree(preLeft, inLeft);
        root->right = buildTree(preRight, inRight);
        return root;
    }
};

/*
preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
root is the preorder[0]
the left side of root in inorder is left subtree
the right side of root in inorder is right subtree
then recursively handle the tree
*/
```

### [106. Construct Binary Tree from Inorder and Postorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/)

#### tag - closed interval [start, end] requires start > end, as start == end still contains 1 element

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        // edge case
        if (inorder.empty() || postorder.empty() || inorder.size() != postorder.size()) return nullptr;

        std::unordered_map<int, int> inorderMap;
        for (int i = 0; i != inorder.size(); ++i) {
            inorderMap[inorder[i]] = i;
        }

        return build(inorder, 0, inorder.size() - 1,
                     postorder, 0, postorder.size() - 1,
                     inorderMap);
    }

private:
    // [inStart, inEnd], [postStart, postEnd]
    TreeNode* build(const vector<int>& inorder, int inStart, int inEnd,
                    const vector<int>& postorder, int postStart, int postEnd,
                    const std::unordered_map<int, int>& inorderMap) {
        // base case
        if (inStart > inEnd || postStart > postEnd) return nullptr;

        auto root = new TreeNode(postorder[postEnd]);

        auto rootIdx = inorderMap.at(root->val);

        auto leftSize = rootIdx - inStart;

        root->left = build(inorder, inStart, inStart + leftSize - 1,
                           postorder, postStart, postStart + leftSize - 1,
                           inorderMap);
        root->right = build(inorder, inStart + leftSize + 1, inEnd,
                            postorder, postStart + leftSize, postEnd - 1,
                            inorderMap);

        return root;
    };
};

/*
inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
root is the postorder[postorder.size() - 1]
the left side of root in inorder is left subtree
the right side of root in inorder is right subtree
then recursively handle the tree
*/
```

### [889. Construct Binary Tree from Preorder and Postorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/)

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        // edge case
        if (preorder.empty() || postorder.empty() || preorder.size() != postorder.size()) return nullptr;

        std::unordered_map<int, int> postorderMap;
        for (int i = 0; i != postorder.size(); ++i) {
            postorderMap[postorder[i]] = i;
        }

        return build(preorder, 0, preorder.size() - 1,
                     postorder, 0, postorder.size() - 1,
                     postorderMap);
    }

    // [preStart, preEnd], [postStart, postEnd]
    TreeNode* build(const vector<int>& preorder, int preStart, int preEnd,
                    const vector<int>& postorder, int postStart, int postEnd,
                    const std::unordered_map<int, int>& postorderMap) {
        // base case
        if (preStart > preEnd) return nullptr;

        auto root = new TreeNode(preorder[preStart]);

        if (preStart == preEnd) return root;

        auto leftRootIdx = postorderMap.at(preorder[preStart + 1]);

        auto leftSize = leftRootIdx - postStart + 1;

        root->left = build(preorder, preStart + 1, preStart + leftSize,
                           postorder, postStart, postStart + leftSize - 1,
                           postorderMap);
        root->right = build(preorder, preStart + leftSize + 1, preEnd,
                            postorder, postStart + leftSize, postEnd - 1,
                            postorderMap);

        return root;
    };
};
```

### [652. Find Duplicate Subtrees](https://leetcode.com/problems/find-duplicate-subtrees/)

#### tag - 如何 Canonical Representation（规范表示）一棵树，加入打印空节点，中序遍历（Inorder） + 空指针 不可以唯一确认一颗 subtree

#### note

1. 如果你的序列化结果中不包含空指针的信息，且你只给出一种遍历顺序，那么你无法还原出唯一的一棵二叉树。
2. 如果你的序列化结果中不包含空指针的信息，且你会给出两种遍历顺序，分两种情况：
    2.1. 如果你给出的是前序和中序，或者后序和中序，那么你可以还原出唯一的一棵二叉树。
    2.2. 如果你给出前序和后序，那么你无法还原出唯一的一棵二叉树。
3. 如果你的序列化结果中包含空指针的信息，且你只给出一种遍历顺序，也要分两种情况：
    3.1. 如果你给出的是前序或者后序，那么你可以还原出唯一的一棵二叉树。
    3.2. 如果你给出的是中序，那么你无法还原出唯一的一棵二叉树。

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        // base case
        if (!root) return {};

        std::unordered_map<string, int> counts;
        std::vector<TreeNode*> res;

        std::function<std::string(TreeNode*)> dfs = [&](TreeNode* node) -> std::string {
            if (!node) return "#";
            
            std::string treeStr = std::to_string(node->val) + "," + dfs(node->left) + "," + dfs(node->right);
            
            if (++counts[treeStr] == 2) {
                res.push_back(node);
            }
            
            return treeStr;
        };
        
        dfs(root);
        return res;
    }
};
```

### [297. Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/)

#### tag - 序列化的思想

#### note

1. 如果你的序列化结果中不包含空指针的信息，且你只给出一种遍历顺序，那么你无法还原出唯一的一棵二叉树。
2. 如果你的序列化结果中不包含空指针的信息，且你会给出两种遍历顺序，分两种情况：
    2.1. 如果你给出的是前序和中序，或者后序和中序，那么你可以还原出唯一的一棵二叉树。
    2.2. 如果你给出前序和后序，那么你无法还原出唯一的一棵二叉树。
3. 如果你的序列化结果中包含空指针的信息，且你只给出一种遍历顺序，也要分两种情况：
    3.1. 如果你给出的是前序或者后序，那么你可以还原出唯一的一棵二叉树。
    3.2. 如果你给出的是中序，那么你无法还原出唯一的一棵二叉树。

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        // base case
        if (!root) return "#";

        return std::to_string(root->val) + "," + serialize(root->left) + "," + serialize(root->right);
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        // edge case
        if (data.empty() || data == "#") return nullptr;

        std::stringstream ss(data);
        return buildTree(ss);
    }

    TreeNode* buildTree(std::stringstream& ss) {
        std::string str;
        
        // base case
        if (!std::getline(ss, str, ',')) {
            return nullptr;
        }

        if (str == "#") {
            return nullptr;
        }

        auto root = new TreeNode(std::stoi(str));
        root->left = buildTree(ss);
        root->right = buildTree(ss);

        return root;
    }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));

/*
1,2,#,#,3,4,#,#,5,#,#
root = "1"
left = "2,#,#""
right = "3,4,#,#,5,#,#"
*/
```

### [230. Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)

```cpp
/**d
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        // edge case
        if (!root) return -1;

        int res = -1;
        traverse(root, k, res);

        return res;
    }

    void traverse(TreeNode* root, int& k, int& res) {
        // base case
        if (!root) return;

        traverse(root->left, k, res);

        --k;
        if (k == 0) {
            res = root->val;
            return;
        }

        traverse(root->right, k, res);
    }
};
```

### [538. Convert BST to Greater Tree](https://leetcode.com/problems/convert-bst-to-greater-tree/)

#### tag - 思路很有趣，自己想的，kudos to 自己

#### note
| 维度 | 「遍历」思维 | 「分解问题」思维 |
| --- | --- | --- |
| **递归函数长啥样** | 通常是单独写一个 void traverse(...) 辅助函数 | 通常直接利用主函数，**有返回值**（如 int, TreeNode） |
| **结果存在哪里** | 通常需要借助**外部变量/全局变量**来记录结果 | 结果通过函数的 **return 值** 一层层拼接返回 |
| **思考问题的视角** | 把目光聚焦在一个节点上：**“我当前在这个节点，我需要干嘛？”** | 把目光聚焦在整棵树上：**“这棵大树的结果，能不能由左右两棵小树的结果推导出来？”** |

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* convertBST(TreeNode* root) {
        int sum = 0;
        traverse(root, sum);
        return root;
    }

    void traverse(TreeNode* root, int& sum) {
        // base case
        if (!root) return;

        traverse(root->right, sum);
        root->val += sum;
        sum = root->val;
        traverse(root->left, sum);
    }
};

/*
left -> root -> right is inorder traversal
the inorder traversal of a BST is in ascending order
so let's change the order to right -> root -> left
the reverse inorder traversal of a BST is in descending order
*/
```

### [236. Lowest Common Ancestor of a Binary Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/)

#### tag - 思路挺难的，要同时在前序和后序位置做判断

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // base case
        if (!root) return nullptr;

        if (root == p || root == q) {
            return root;
        }

        auto left = lowestCommonAncestor(root->left, p, q);
        auto right = lowestCommonAncestor(root->right, p, q);

        if (left && right) {
            return root;
        }

        return left ? left : right;
    }
};

/*
if a node can find p and q in its left and right subtrees respectively,
then this node is their lowest common ancestor
*/
```

### [509. Fibonacci Number](https://leetcode.com/problems/fibonacci-number/)

```cpp
class Solution {
public:
    int fib(int n) {
        // edge case
        if (n < 0) return -1;

        // base case
        if (n <= 1) return n;

        std::vector<int> dp(n + 1, 0);
        dp[0] = 0;
        dp[1] = 1;
        for (int i = 2; i <= n; ++i) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }

        return dp[n];
    }
};
```

### [70. Climbing Stairs](https://leetcode.com/problems/climbing-stairs/)

```cpp
class Solution {
public:
    int climbStairs(int n) {
        // edge case
        if (n < 1 || n > 45) return -1;

        // base case
        if (n == 1 || n == 2) return n;

        std::vector<int> dp(n + 1, 0);
        dp[1] = 1;
        dp[2] = 2;
        for (int i = 3; i <= n; ++i) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }

        return dp[n];
    }
};
```

### [88. Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/)

#### tag - too many edge cases like nums1 = [4, 5, 6, 0, 0, 0], nums2 = [1, 2, 3]

```cpp
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        // edge case
        if (m + n <= 0) return;

        int ptr1 = m - 1;
        int ptr2 = n - 1;
        int i = m + n -1;

        while (ptr1 >= 0 && ptr2 >= 0) {
            if (nums2[ptr2] >= nums1[ptr1]) {
                nums1[i] = nums2[ptr2];
                --ptr2;
            } else {
                nums1[i] = nums1[ptr1];
                --ptr1;
            }

            --i;
        }

        while (ptr2 >= 0) {
            nums1[i] = nums2[ptr2];
            --i;
            --ptr2;
        }
    }
};

/*
use two pointers
from the back to the front
*/
```

### [804. Unique Morse Code Words](https://leetcode.com/problems/unique-morse-code-words/)

```cpp
class Solution {
public:
    int uniqueMorseRepresentations(vector<string>& words) {
        // edge case
        if (words.empty()) return 0;

        static const std::vector<std::string> codes = {".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};

        std::unordered_set<std::string> uset;

        for (const auto& word: words) {
            std::string transformation;
            for (const auto ch : word) {
                transformation.append(codes[ch - 'a']);
            }
            uset.insert(transformation);
        }

        return uset.size();
    }
};
```

### [322. Coin Change](https://leetcode.com/problems/coin-change/)

#### memo

```cpp
static const int NOT_COMPUTED = -2;

class Solution {
private:
    std::vector<int> memo;

public:
    int coinChange(vector<int>& coins, int amount) {
        memo = std::vector<int>(amount + 1, NOT_COMPUTED);
        return dp(coins, amount);
    }

    int dp(vector<int>& coins, int amount) {
        // edge case
        if (amount < 0) return -1;

        // base case
        if (amount == 0) return 0;

        if (memo[amount] != NOT_COMPUTED) return memo[amount];

        int res = INT_MAX;

        for (const auto coin : coins) {
            int subRes = dp(coins, amount - coin);
            if (subRes != -1) {
                res = std::min(res, subRes + 1);
            }
        }

        memo[amount] = res != INT_MAX ? res : -1;
        return memo[amount];
    }
};
```

#### dp table

```cpp
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // edge case
        if (amount < 0) return -1;

        std::vector<int> dp(amount + 1, INT_MAX - 1);
        // base case
        dp[0] = 0;
        
        for (int i = 0; i < dp.size(); ++i) {
            for (const auto coin : coins) {
                if (i < coin) continue;
                dp[i] = std::min(dp[i], dp[i - coin] + 1);
            }
        }

        return dp[amount] != (INT_MAX - 1) ? dp[amount] : -1;
    }
};
```

### [46. Permutations](https://leetcode.com/problems/permutations/)

#### tag - 最经典的回溯题目

```cpp
class Solution {
private:
    void backtrack(const vector<int>& nums, std::vector<int>& path, std::vector<bool>& used, std::vector<std::vector<int>>& res) {
        if (path.size() == nums.size()) {
            // collect result
            res.push_back(path);
            return;
        }

        for (int i = 0; i < nums.size(); ++i) {
            if (used[i]) continue;

            // make decision
            path.push_back(nums[i]);
            used[i] = true;
            backtrack(nums, path, used, res);
            // cancel decision
            used[i] = false;
            path.pop_back();
        }
    }

public:
    vector<vector<int>> permute(vector<int>& nums) {
        // edge case
        if (nums.empty()) return {};

        std::vector<int> path;
        std::vector<bool> used(nums.size(), false);
        std::vector<std::vector<int>> res;
        backtrack(nums, path, used, res);
        return res;
    }
};
```

### [140. Word Break II](https://leetcode.com/problems/word-break-ii/)

#### tag - dp table 的定义挺难想，因为中间没有结果的 dp 可以为空数组，没想到。计算下标要十分注意，dp[i] 代表 s[0...i - 1]。复杂度分析很难，这道题可以多做

```cpp
class Solution {
private:
    // returns all possible sentences formed from s[startIndex...n-1].
    std::vector<std::string> dfs(const std::string& s,
                                 const std::unordered_set<std::string>& words, 
                                 int startIndex,
                                 std::unordered_map<int, std::vector<std::string>>& memo) {
        if (startIndex == s.size()) {
            return {""};
        }

        if (memo.count(startIndex)) {
            return memo[startIndex];
        }

        std::vector<std::string> res;

        for (int i = startIndex + 1; i <= s.size(); ++i) {
            const auto subStr = s.substr(startIndex, i - startIndex);
            if (!words.count(subStr)) {
                continue;
            }

            const auto sentences = dfs(s, words, i, memo);

            for (const auto& sentence : sentences) {
                if (sentence.empty()) {
                    res.push_back(subStr);
                } else {
                    res.push_back(subStr + " " + sentence);
                }
            }
        }

        return memo[startIndex] = res;
    }

public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        // edge case
        if (s.empty() || wordDict.empty()) {
            return {};
        }

        const int n = s.size();

        std::unordered_set<std::string> words(wordDict.begin(), wordDict.end());
        std::unordered_map<int, std::vector<std::string>> memo;

        return dfs(s, words, 0, memo);
    }
};
```

```cpp
class Solution {
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        // edge case
        if (s.empty() || wordDict.empty()) {
            return {};
        }

        const int n = s.size();

        std::unordered_set<std::string> words(wordDict.begin(), wordDict.end());

        // dp[i] all possible valid sentences that can be formed from s[0...i - 1]
        // state transition:
        // if s[j...i-1] is a valid dictionary word, append it to every valid sentence in dp[j]
        std::vector<std::vector<std::string>> dp(n + 1);

        // initialize dp table
        dp[0] = {""};

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                auto sub = s.substr(j, i - j);
                if (dp[j].empty() || !words.count(sub)) {
                    continue;
                }

                for (const auto& prefix : dp[j]) {
                    if (prefix.empty()) {
                        dp[i].push_back(sub);
                    } else {
                        dp[i].push_back(prefix + " " + sub);
                    }
                }
            }
        }

        return dp[n];
    }
};

/*
Time Complexity: O(D + n^3 + n * 2^n)
Space Complexity: O(D + n * 2^n)

where:
- n is the length of s.
- D is the total number of characters in wordDict.

In the worst case, there are 2^(n-1) possible
ways to split the string, since each position
between two adjacent characters can either
have a space or not.

Constructing each sentence takes O(n) time.
*/
```

### [2. Add Two Numbers](https://leetcode.com/problems/add-two-numbers/)

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        auto dummyNode = new ListNode();
        auto current = dummyNode;
        int carry = 0;
        while (l1 || l2) {
            int val1 = l1 ? l1->val : 0;
            int val2 = l2 ? l2->val : 0;

            int sum = val1 + val2 + carry;

            carry = sum / 10;
            current->next = new ListNode(sum % 10);
            current = current->next;

            if (l1) l1 = l1->next;
            if (l2) l2 = l2->next;
        }

        if (carry > 0) {
            current->next = new ListNode(carry);
            current = current->next;
        }

        return dummyNode->next;
    }
};
```

### [199. Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/)

#### bfs

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;

        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            auto length = q.size();
            while (length--) {
                auto node = q.front();
                q.pop();
                if (length == 0) res.push_back(node->val);
                
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }

        return res;
    }
};
```

#### dfs

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        // edge case
        if (!root) return {};

        std::vector<int> res;

        dfs(root, 0, res);

        return res;
    }

    void dfs(TreeNode* root, int depth, std::vector<int>& res) {
        // base case
        if (!root) return;

        if (depth == res.size()) res.push_back(root->val);
        dfs(root->right, depth + 1, res);
        dfs(root->left, depth + 1, res);
    }
};
```

### [1022. Sum of Root To Leaf Binary Numbers](https://leetcode.com/problems/sum-of-root-to-leaf-binary-numbers/)

#### dfs

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int sumRootToLeaf(TreeNode* root) {
        // edge case
        if (!root) return -1;

        std::vector<int> nums;
        std::string binaryStr;
        dfs(root, binaryStr, nums);

        int res = 0;
        for (const auto num : nums) {
            res += num;
        }

        return res;
    }

    void dfs(TreeNode* root, std::string& binaryStr, std::vector<int>& nums) {
        // base case
        if (!root) return;

        binaryStr += std::to_string(root->val);

        // collect result
        if (!root->left && !root->right) {
            nums.push_back(std::stoi(binaryStr, nullptr, 2));
            binaryStr.pop_back();
            return;
        }

        dfs(root->left, binaryStr, nums);
        dfs(root->right, binaryStr, nums);

        binaryStr.pop_back();
    }
};
```

#### bfs

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int sumRootToLeaf(TreeNode* root) {
        // edge case
        if (!root) return -1;

        std::vector<int> nums;

        std::queue<std::pair<TreeNode*, std::string>> q;
        q.push({root, std::to_string(root->val)});

        while (!q.empty()) {
            auto length = q.size();
            while (length--) {
                auto pair = q.front();
                q.pop();

                // collect result
                if (!pair.first->left && !pair.first->right) {
                    nums.push_back(std::stoi(pair.second, nullptr, 2));
                    continue;
                }

                if (pair.first->left) q.push({pair.first->left, pair.second + std::to_string(pair.first->left->val)});
                if (pair.first->right) q.push({pair.first->right, pair.second + std::to_string(pair.first->right->val)});
            }
        }

        int res = 0;
        for (const auto num : nums) {
            res += num;
        }

        return res;
    }
};
```

### [958. Check Completeness of a Binary Tree](https://leetcode.com/problems/check-completeness-of-a-binary-tree/)

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    bool isCompleteTree(TreeNode* root) {
        // edge case
        if (!root) return true;

        bool firstEncounterNullNode = false;

        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            auto length = q.size();
            while (length--) {
                auto node = q.front();
                q.pop();

                if (node->left) {
                    if (firstEncounterNullNode) return false;
                    q.push(node->left);
                } else {
                    firstEncounterNullNode = true;
                }

                if (node->right) {
                    if (firstEncounterNullNode) return false;
                    q.push(node->right);
                } else {
                    firstEncounterNullNode = true;
                }
            }
        }

        return true;
    }
};

/*
a binary tree is a complete binary tree if and only if:
during a level-order traversal (BFS), once a null (empty) node is encountered, there must be no non-null nodes after it
*/
```

### [37. Sudoku Solver](https://leetcode.com/problems/sudoku-solver/)

```cpp
class Solution {
private:
    bool isFound = false;

    bool isValid(const vector<vector<char>>& board, int row, int column, char num) {
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == num) return false;
            if (board[i][column] == num) return false;
            if (board[(row / 3) * 3 + i / 3][(column / 3) * 3 + i % 3] == num) return false;
        }

        return true;
    }

    void backtrack(vector<vector<char>>& board, int index) {
        // prune
        if (isFound) return;

        int m = 9;
        int n = 9;

        // collect result
        if (index == m * n) {
            isFound = true;
            return;
        }

        int i = index / 9;
        int j = index % 9;

        if (board[i][j] != '.') {
            backtrack(board, index + 1);
            return;
        }

        for (char ch = '1'; ch <= '9'; ++ch) {
            if (!isValid(board, i, j, ch)) continue;

            // make decision
            board[i][j] = ch;
            backtrack(board, index + 1);
            if (isFound) return;
            // cancel decision
            board[i][j] = '.';
        }
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        backtrack(board, 0);
    }
};
```

### [51. N-Queens](https://leetcode.com/problems/n-queens/)

```cpp
class Solution {
private:
    bool isValid(const vector<string>& board, int row, int col) {
        int n = board.size();
        for (int i = 0; i < row; ++i) {
            if (board[i][col] == 'Q')
                return false;
        }
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j) {
            if (board[i][j] == 'Q')
                return false;
        }
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j) {
            if (board[i][j] == 'Q')
                return false;
        }
        return true;
    }

    void backtrack(std::vector<std::string>& board, int row, std::vector<std::vector<std::string>>& res) {
        // base case
        if (row == board.size()) {
            // collect result
            res.push_back(board);
            return;
        }

        for (int col = 0; col < board[0].size(); ++col) {
            if (!isValid(board, row, col)) continue;

            // make decision
            board[row][col] = 'Q';

            backtrack(board, row + 1, res);

            // cancel decision
            board[row][col] = '.';
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        // edge case
        if (n < 1 || n > 9) return {};

        std::vector<std::string> board(n, std::string(n, '.'));
        std::vector<std::vector<std::string>> res;
        backtrack(board, 0, res);
        return res;
    }
};
```

### [52. N-Queens II](https://leetcode.com/problems/n-queens-ii/)

```cpp
class Solution {
private:
    bool isValid(const vector<string>& board, int row, int col) {
        int n = board.size();
        for (int i = 0; i < row; ++i) {
            if (board[i][col] == 'Q')
                return false;
        }
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j) {
            if (board[i][j] == 'Q')
                return false;
        }
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j) {
            if (board[i][j] == 'Q')
                return false;
        }
        return true;
    }

    void backtrack(std::vector<std::string>& board, int row, std::vector<std::vector<std::string>>& res) {
        // base case
        if (row == board.size()) {
            // collect result
            res.push_back(board);
            return;
        }

        for (int col = 0; col < board[0].size(); ++col) {
            if (!isValid(board, row, col)) continue;

            // make decision
            board[row][col] = 'Q';

            backtrack(board, row + 1, res);

            // cancel decision
            board[row][col] = '.';
        }
    }

public:
    int totalNQueens(int n) {
        // edge case
        if (n < 1 || n > 9) return 0;

        std::vector<std::string> board(n, std::string(n, '.'));
        std::vector<std::vector<std::string>> res;
        backtrack(board, 0, res);
        return res.size();
    }
};
```

### [78. Subsets](https://leetcode.com/problems/subsets/)

```cpp
class Solution {
private:
    void backtrack(std::vector<int>& nums, std::vector<int>& path, std::vector<std::vector<int>>& res, int index) {
        // collect result
        res.push_back(path);

        for (int i = index; i < nums.size(); ++i) {
            // make decision
            path.push_back(nums[i]);

            backtrack(nums, path, res, i + 1);

            // cancel decision
            path.pop_back();
        }
    }

public:
    vector<vector<int>> subsets(vector<int>& nums) {
        // edge case
        if (nums.empty()) return {};

        std::vector<std::vector<int>> res;
        std::vector<int> path;
        backtrack(nums, path, res, 0);
        return res;
    }
};
```

### [77. Combinations](https://leetcode.com/problems/combinations/)

```cpp
class Solution {
private:
    void backtrack(int n, int k, int index, std::vector<int>& path, std::vector<std::vector<int>>& res) {
        // collect data
        if (path.size() == k) {
            res.push_back(path);
            return;
        }

        for (int i = index; i <= n; ++i) {
            // make decision
            path.push_back(i);

            backtrack(n, k, i + 1, path, res);

            // cancel decision
            path.pop_back();
        }
    }

public:
    vector<vector<int>> combine(int n, int k) {
        // edge case
        if (n < 1 || n < k) return {};

        std::vector<int> path;
        std::vector<std::vector<int>> res;
        backtrack(n, k, 1, path, res);
        return res;
    }
};
```

### [90. Subsets II](https://leetcode.com/problems/subsets-ii/)

```cpp
class Solution {
private:
    void backtrack(std::vector<int>& nums, std::vector<int>& path, std::vector<std::vector<int>>& res, int index) {
        // collect result
        res.push_back(path);

        for (int i = index; i < nums.size(); ++i) {
            if (i > index && nums[i] == nums[i - 1]) continue;
            // make decision
            path.push_back(nums[i]);

            backtrack(nums, path, res, i + 1);

            // cancel decision
            path.pop_back();
        }
    }

public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        // edge case
        if (nums.empty()) return {};

        std::sort(nums.begin(), nums.end());

        std::vector<std::vector<int>> res;
        std::vector<int> path;
        backtrack(nums, path, res, 0);
        return res;
    }
};
```

### [40. Combination Sum II](https://leetcode.com/problems/combination-sum-ii/)

```cpp
class Solution {
private:
    void backtrack(vector<int>& candidates, int target, int sum, int index, std::vector<int>& path, std::vector<std::vector<int>>& res) {
        // collect result
        if (sum == target) {
            res.push_back(path);
            return;
        }

        for (int i = index; i < candidates.size(); ++i) {
            if (sum + candidates[i] > target) continue;
            if (i > index && candidates[i] == candidates[i - 1]) continue;

            // make decision
            path.push_back(candidates[i]);

            backtrack(candidates, target, sum + candidates[i], i + 1, path, res);

            // cancel decision
            path.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        // edge case
        if (candidates.empty()) return {};

        std::sort(candidates.begin(), candidates.end());

        std::vector<int> path;
        std::vector<std::vector<int>> res;
        backtrack(candidates, target, 0, 0, path, res);
        return res;
    }
};
```

### [47. Permutations II](https://leetcode.com/problems/permutations-ii/)

```cpp
class Solution {
private:
    void backtrack(std::vector<int>& nums, std::vector<int>& path, std::set<int>& used, std::vector<std::vector<int>>& res) {
        // collect result
        if (path.size() == nums.size()) {
            res.push_back(path);
            return;
        }

        for (int i = 0; i < nums.size(); ++i) {
            if (used.count(i)
                || (i > 0 && nums[i] == nums[i - 1] && !used.count(i - 1))) continue;

            // make decision
            path.push_back(nums[i]);
            used.insert(i);

            backtrack(nums, path, used, res);

            // cancel decision
            used.erase(i);
            path.pop_back();
        }
    }

public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        // edge case
        if (nums.empty()) return {};

        std::sort(nums.begin(), nums.end());

        std::vector<int> path;
        std::set<int> used;
        std::vector<std::vector<int>> res;
        backtrack(nums, path, used, res);
        return res;
    }
};
```

### [39. Combination Sum](https://leetcode.com/problems/combination-sum/)

```cpp
class Solution {
private:
    void backtrack(std::vector<int>& candidates, int target, int sum, int index, std::vector<int>& path, std::vector<std::vector<int>>& res) {
        // collect result
        if (sum == target) {
            res.push_back(path);
            return;
        }

        for (int i = index; i < candidates.size(); ++i) {
            if (sum + candidates[i] > target) break;

            // make decision
            path.push_back(candidates[i]);
            sum += candidates[i];

            backtrack(candidates, target, sum, i, path, res);

            // cancel decision
            sum -= candidates[i];
            path.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        // edge case
        if (candidates.empty()) return {};

        std::sort(candidates.begin(), candidates.end());

        std::vector<int> path;
        std::vector<std::vector<int>> res;
        backtrack(candidates, target, 0, 0, path, res);
        return res;
    }
};
```

### [22. Generate Parentheses](https://leetcode.com/problems/generate-parentheses/)

#### template solution, not a good solution

```cpp
class Solution {
private:
    void backtrack(const std::string& str, std::stack<char>& stk, std::string& path, std::set<int>& used, std::vector<std::string>& res) {
        // collect result
        if (path.size() == str.size() && stk.empty()) {
            res.push_back(path);
            return;
        }

        for (int i = 0; i < str.size(); ++i) {
            // prune
            if (used.count(i)) continue;
            if (i > 0 && str[i] == str[i - 1] && !used.count(i - 1)) continue;

            // make decision
            path.push_back(str[i]);
            used.insert(i);
            auto tmpStk = stk;
            if ((str[i] == ')' && !stk.empty() && stk.top() == '(')) {
                stk.pop();
            } else {
                stk.push(str[i]);
            }

            backtrack(str, stk, path, used, res);

            // cancel decision
            stk = tmpStk;
            used.erase(i);
            path.pop_back();
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        // edge case
        if (n < 1) return {};

        std::string str = std::string(n, '(') + std::string(n, ')');
        std::stack<char> stk;
        std::string path;
        std::set<int> used;
        std::vector<std::string> res;
        backtrack(str, stk, path, used, res);

        return res;
    }
};
```

#### smarter solution

```cpp
class Solution {
private:
    void backtrack(int n, int left, int right, std::string& path, std::vector<std::string>& res) {
        // collect result
        if (path.size() == n * 2) {
            res.push_back(path);
            return;
        }

        if (left < n) {
            path.push_back('(');
            backtrack(n, left + 1, right, path, res);
            path.pop_back();
        }

        if (right < left) {
            path.push_back(')');
            backtrack(n, left, right + 1, path, res);
            path.pop_back();
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        // edge case
        if (n < 1) return {};

        std::string path;
        std::vector<std::string> res;
        backtrack(n, 0, 0, path, res);

        return res;
    }
};
```

### [200. Number of Islands](https://leetcode.com/problems/number-of-islands/)

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

    void bfs(std::vector<std::vector<char>>& grid, int x, int y) {
        const int m = grid.size();
        const int n = grid[0].size();

        std::queue<std::pair<int, int>> q;
        q.push({x, y});
        grid[x][y] = '0';

        while (!q.empty()) {
            auto current = q.front();
            q.pop();

            for (const auto& [dx, dy] : directions) {
                int nextX = current.first + dx;
                int nextY = current.second + dy;

                if (nextX < 0 || nextX >= m ||
                    nextY < 0 || nextY >= n ||
                    grid[nextX][nextY] == '0') {
                    continue;
                }

                q.push({nextX, nextY});
                grid[nextX][nextY] = '0';
            }
        }
    }

    void dfs(std::vector<std::vector<char>>& grid, int x, int y) {
        const int m = grid.size();
        const int n = grid[0].size();

        // base case
        if (x < 0 || x >= m ||
            y < 0 || y >= n ||
            grid[x][y] == '0') {
            return;
        }

        grid[x][y] = '0';

        for (const auto& [dx, dy] : directions) {
            dfs(grid, x + dx, y + dy);
        }
    }

    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }

        const int m = grid.size();
        const int n = grid[0].size();
        const int l = m * n;

        // initialize union find
        parent.resize(l);
        size.resize(l, 1);
        for (int i = 0; i < l; ++i) {
            parent[i] = i;
        }

        int count = 0;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '0') {
                    continue;
                }

                ++count;
            }
        }

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '0') {
                    continue;
                }

                int id = i * n + j;

                for (const auto& [dx, dy] : directions) {
                    int x = i + dx;
                    int y = j + dy;

                    if (x < 0 || x >= m ||
                        y < 0 || y >= n ||
                        grid[x][y] == '0') {
                        continue;
                    }

                    int neighborId = x * n + y;

                    if (!unite(id, neighborId)) {
                        continue;
                    }

                    --count;
                }
            }
        }

        return count;
    }
};

/*
grid:
1 1 1 1 1 1 1 1 ...
1 1 1 1 1 1 1 1 ...
1 1 1 1 1 1 1 1 ...

bfs, O(min(m, n)):
0 1 2 3 [4] 5 6 ...
1 2 3 [4] 5 6 7 ...
2 3 [4] 5 6 7 8 ...

grid:
1 0 0 0 1 0 0 0 1 0 0 0 1
1 0 0 0 1 0 0 0 1 0 0 0 1
1 1 1 1 1 0 0 0 1 1 1 1 1
1 0 1 0 1 0 0 0 1 0 1 0 1
1 0 1 0 1 0 0 0 1 0 1 0 1
0 0 1 0 0 0 0 0 0 0 1 0 0
0 0 1 1 1 1 1 1 1 1 1 0 0
0 0 1 0 0 0 0 0 0 0 1 0 0
1 0 1 0 1 0 0 0 1 0 1 0 1
1 0 1 0 1 0 0 0 1 0 1 0 1
1 1 1 1 1 0 0 0 1 1 1 1 1
1 0 0 0 1 0 0 0 1 0 0 0 1
1 0 0 0 1 0 0 0 1 0 0 0 1

bfs, O(m * n):
12  .  .  . 12  .  .  . 12  .  .  . 12
11  .  .  . 11  .  .  . 11  .  .  . 11
10  9  8  9 10  .  .  . 10  9  8  9 10
11  .  7  . 11  .  .  . 11  .  7  . 11
12  .  6  . 12  .  .  . 12  .  6  . 12
 .  .  5  .  .  .  .  .  .  .  5  .  .
 .  .  4  3  2  1  S  1  2  3  4  .  .
 .  .  5  .  .  .  .  .  .  .  5  .  .
12  .  6  . 12  .  .  . 12  .  6  . 12
11  .  7  . 11  .  .  . 11  .  7  . 11
10  9  8  9 10  .  .  . 10  9  8  9 10
11  .  .  . 11  .  .  . 11  .  .  . 11
12  .  .  . 12  .  .  . 12  .  .  . 12

bfs:
Time Complexity: O(m * n)
Space Complexity: O(m * n)

grid:
1 1 1 1
0 0 0 1
1 1 1 1
1 0 0 0
1 1 1 1

dfs:
Time Complexity: O(m * n)
Space Complexity: O(m * n)

union find:
Time Complexity: O(m * n + l * alpha(m * n)), where l is the size of land
Space Complexity: O(m * n)
*/
```

### [1254. Number of Closed Islands](https://leetcode.com/problems/number-of-closed-islands/)

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, -1},
        {0, 1},
        {1, 0},
        {-1, 0},
    };

public:
    int closedIsland(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) return 0;

        auto rows = grid.size();
        auto cols = grid[0].size();
        int res = 0;

        for (int r = 0; r < rows; ++r) {
            bfs(grid, r, 0);
            bfs(grid, r, cols - 1);
        }

        for (int c = 0; c < cols; ++c) {
            bfs(grid, 0, c);
            bfs(grid, rows - 1, c);
        }

        for (int r = 1; r < rows - 1; ++r) {
            for (int c = 1; c < cols - 1; ++c) {
                if (grid[r][c] == 0) {
                    ++res;
                    bfs(grid, r, c);
                }
            }
        }

        return res;
    }

private:
    void dfs(std::vector<std::vector<int>>& grid, int r, int c) {
        auto rows = grid.size();
        auto cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == 1) return;

        grid[r][c] = 1;

        for (const auto [dx, dy] : directions) {
            auto x = r + dx;
            auto y = c + dy;

            dfs(grid, x, y);
        }
    }

    void bfs(std::vector<std::vector<int>>& grid, int r, int c) {
        auto rows = grid.size();
        auto cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == 1) return;

        std::queue<std::pair<int, int>> q;

        q.push({r, c});
        grid[r][c] = 1;

        while (!q.empty()) {
            auto [curx, cury] = q.front();
            q.pop();

            for (const auto [dx, dy] : directions) {
                auto x = curx + dx;
                auto y = cury + dy;

                if (x < rows && x >= 0
                    && y < cols && y >= 0
                    && grid[x][y] == 0) {
                    grid[x][y] = 1;
                    q.push({x, y});
                }
            }
        }
    }
};
```

### [797. All Paths From Source to Target](https://leetcode.com/problems/all-paths-from-source-to-target/)

```cpp
class Solution {
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        // edge case
        if (graph.empty() || graph[0].empty()) return {};
        
        std::vector<int> path;
        path.push_back(0);
        std::vector<std::vector<int>> res;

        backtrack(graph, path, res, 0);

        return res;
    }

    void backtrack(std::vector<std::vector<int>>& graph, std::vector<int>& path, std::vector<std::vector<int>>& res, int startIndex) {
        // collect result
        const int target = graph.size() - 1;
        if (startIndex == target) {
            res.push_back(path);
            return;
        }

        for (const auto nextIndex : graph[startIndex]) {
            // make decision
            path.push_back(nextIndex);

            backtrack(graph, path, res, nextIndex);

            // cancel decision
            path.pop_back();
        }
    }
};
```

### [695. Max Area of Island](https://leetcode.com/problems/max-area-of-island/)

```cpp
class Solution {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) return 0;

        int rows = grid.size();
        int cols = grid[0].size();
        int maxArea = 0;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 1) {
                    int area = 0;
                    bfs(grid, r, c, area);
                    if (area > maxArea) {
                        maxArea = area;
                    }
                }
            }
        }

        return maxArea;
    }

private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, -1},
        {0, 1},
        {1, 0},
        {-1, 0},
    };

    void dfs(std::vector<std::vector<int>>& grid, int r, int c, int& area) {
        int rows = grid.size();
        int cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows ||
            c < 0 || c >= cols ||
            grid[r][c] == 0) {
            return;
        }

        ++area;
        grid[r][c] = 0;

        for (const auto& [dx, dy] : directions) {
            int x = r + dx;
            int y = c + dy;

            dfs(grid, x, y, area);
        }
    }

    void bfs(std::vector<std::vector<int>>& grid, int r, int c, int& area) {
        int rows = grid.size();
        int cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows ||
            c < 0 || c >= cols ||
            grid[r][c] == 0) {
            return;
        }

        ++area;
        grid[r][c] = 0;

        std::queue<std::pair<int, int>> q;
        q.push({r, c});

        while (!q.empty()) {
            auto [curR, curC] = q.front();
            q.pop();

            for (const auto& [dx, dy] : directions) {
                int x = curR + dx;
                int y = curC + dy;

                if (x < 0 || x >= rows ||
                    y < 0 || y >= cols ||
                    grid[x][y] == 0) {
                    continue;
                }

                grid[x][y] = 0;
                ++area;
                q.push({x, y});
            }
        }
    }
};
```

### [1905. Count Sub Islands](https://leetcode.com/problems/count-sub-islands/)

```cpp
class Solution {
public:
    int countSubIslands(vector<vector<int>>& grid1, vector<vector<int>>& grid2) {
        // edge case
        if (grid1.empty() || 
            grid1[0].empty() ||
            grid1.size() != grid2.size() || 
            grid1[0].size() != grid2[0].size()) {
            return 0;
        }

        int res = 0;
        int rows = grid1.size();
        int cols = grid1[0].size();

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid1[r][c] == 0 && grid2[r][c] == 1) {
                    bfs(grid2, r, c);
                }
            }
        }

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid2[r][c] == 1) {
                    ++res;
                    bfs(grid2, r, c);
                }
            }
        }

        return res;
    }

private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, -1},
        {0, 1},
        {1, 0},
        {-1, 0},
    };

    void dfs(std::vector<std::vector<int>>& grid, int r, int c) {
        int rows = grid.size();
        int cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows ||
            c < 0 || c >= cols ||
            grid[r][c] == 0) {
            return;
        }

        grid[r][c] = 0;

        for (const auto& [dx, dy] : directions) {
            int x = r + dx;
            int y = c + dy;

            dfs(grid, x, y);
        }
    }

    void bfs(std::vector<std::vector<int>>& grid, int r, int c) {
        int rows = grid.size();
        int cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows ||
            c < 0 || c >= cols ||
            grid[r][c] == 0) {
            return;
        }

        grid[r][c] = 0;

        std::queue<std::pair<int, int>> q;
        q.push({r, c});

        while (!q.empty()) {
            auto [curR, curC] = q.front();
            q.pop();

            for (const auto& [dx, dy] : directions) {
                int x = curR + dx;
                int y = curC + dy;

                if (x < 0 || x >= rows ||
                    y < 0 || y >= cols ||
                    grid[x][y] == 0) {
                    continue;
                }

                grid[x][y] = 0;
                q.push({x, y});
            }
        }
    }
};
```

### [694. Number of Distinct Islands](https://leetcode.com/problems/number-of-distinct-islands/)

```cpp
class Solution {
public:
    int numDistinctIslands(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) return 0;

        int rows = grid.size();
        int cols = grid[0].size();
        std::unordered_set<std::string> islands;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 1) {
                    std::string str;
                    dfs(grid, r, c, str, 0);
                    islands.insert(str);
                }
            }
        }

        return islands.size();
    }

private:
    void dfs(std::vector<std::vector<int>>& grid, int r, int c, std::string& str, int direction) {
        int rows = grid.size();
        int cols = grid[0].size();

        // base case
        if (r < 0 || r >= rows ||
            c < 0 || c >= cols ||
            grid[r][c] == 0) {
            return;
        }

        grid[r][c] = 0;

        str += std::to_string(direction) + ",";

        dfs(grid, r - 1, c, str, 1);
        dfs(grid, r + 1, c, str, 2);
        dfs(grid, r, c - 1, str, 3);
        dfs(grid, r, c + 1, str, 4);

        str += std::to_string(-direction) + ",";
    }
};
```

```cpp
class Solution {
public:
    int numDistinctIslands(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) return 0;

        int m = grid.size();
        int n = grid[0].size();
        std::unordered_set<std::string> islands;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 1) {
                    std::string str;
                    dfs(grid, i, j, i, j, str);
                    islands.insert(str);
                }
            }
        }

        return islands.size();
    }

private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

    void dfs(std::vector<std::vector<int>>& grid, 
             int x, int y, 
             int originX, int originY, 
             std::string& str) {
        int m = grid.size();
        int n = grid[0].size();

        // base case
        if (x < 0 || x >= m ||
            y < 0 || y >= n ||
            grid[x][y] == 0) {
            return;
        }

        grid[x][y] = 0;
        
        str += std::to_string(x - originX) + std::to_string(y - originY) + ",";

        for (const auto& [dx, dy] : directions) {
            dfs(grid, x + dx, y + dy, originX, originY, str);
        }
    }
};

/*
Time Complexity: O(m * n)
Space Complexity: O(m * n)
*/
```

### [23. Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/)

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // edge case
        if (lists.empty()) return {};

        auto cmp = [](ListNode* a, ListNode* b) {
            return a->val > b->val;
        };
        std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(cmp)> pq;

        for (auto& node : lists) {
            while (node) {
                pq.push(node);
                node = node->next;
            }
        }

        auto dummyHead = new ListNode(0);
        auto cur = dummyHead;
        while (!pq.empty()) {
            auto newNode = new ListNode(pq.top()->val);
            pq.pop();
            cur->next = newNode;
            cur = cur->next;
        }

        return dummyHead->next;
    }
};
```

### [241. Different Ways to Add Parentheses](https://leetcode.com/problems/different-ways-to-add-parentheses/)

```cpp
class Solution {
private:
    static inline const std::unordered_set<char> operators = {'+', '-', '*'};
    std::unordered_map<std::string, std::vector<int>> memo;

public:
    vector<int> diffWaysToCompute(string expression) {
        // base case
        if (expression.empty()) return {};

        if (memo.count(expression)) {
            return memo[expression];
        }

        vector<int> res;

        for (int i = 0; i < expression.size(); ++i) {
            if (!operators.count(expression[i])) {
                continue;
            }

            auto leftRes = diffWaysToCompute(expression.substr(0, i));
            auto rightRes = diffWaysToCompute(expression.substr(i + 1));

            for (const auto left : leftRes) {
                for (const auto right : rightRes) {
                    if (expression[i] == '+') {
                        res.push_back(left + right);
                    } else if (expression[i] == '-') {
                        res.push_back(left - right);
                    } else if (expression[i] == '*') {
                        res.push_back(left * right);
                    }
                }
            }
        }

        if (res.empty()) {
            res.push_back(std::stoi(expression));
        }

        memo[expression] = res;

        return res;
    }
};
```

### [300. Longest Increasing Subsequence](https://leetcode.com/problems/longest-increasing-subsequence/)

#### tag - TODO: LIS 二分算法需掌握

#### recursive

```cpp
class Solution {
private:
    std::unordered_map<int, int> memo;

    int lengthOfLIS(vector<int>& nums, int startIndex) {
        if (memo.count(startIndex)) {
            return memo[startIndex];
        }

        int res = 1;

        for (int i = startIndex + 1; i < nums.size(); ++i) {
            if (nums[i] > nums[startIndex]) {
                res = std::max(res, 1 + lengthOfLIS(nums, i));
            }
        }

        memo[startIndex] = res;
        
        return res;
    }

public:
    int lengthOfLIS(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        int res = 1;
        
        for (int i = 0; i < nums.size(); ++i) {
            res = std::max(res, lengthOfLIS(nums, i));
        }

        return res;
    }
};
```

#### dp[i] represents the length of LIS ending exactly with nums[i]

```cpp
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        int res = 0;
        std::vector<int> dp(nums.size(), 1);
        for (int i = 0; i < nums.size(); ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[i] > nums[j]) {
                    dp[i] = std::max(dp[i], dp[j] + 1);
                }
            }
            res = std::max(res, dp[i]);
        }

        return res;
    }
};
```

#### dp[i] represents the minimum ending value of any increasing subsequence of length i + 1

```cpp
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // edge case
        if (nums.empty()) return 0;

        std::vector<int> dp;

        for (const auto num : nums) {
            auto it = std::lower_bound(dp.begin(), dp.end(), num);
            if (it == dp.end()) {
                dp.push_back(num);
            } else {
                *it = num;
            }
        }

        return dp.size();
    }
};
```

### [354. Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/)

#### tag - std::sort 要求比较函数 comp(a,b) 必须满足严格弱序（strict weak ordering）：
comp(a,a) 必须返回 false
如果 comp(a,b) 为 true，则 comp(b,a) 必须为 false
传递性规则必须成立

#### tag - TODO: LIS 二分算法需掌握

```cpp
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        // edge case
        if (envelopes.empty()) return 0;

        std::sort(envelopes.begin(), envelopes.end(), [](vector<int>& a, vector<int>& b) {
            if (a.front() != b.front()) {
                return a.front() < b.front();
            } else {
                return a.back() < b.back();
            }
        });

        int res = 1;
        vector<int> dp(envelopes.size(), 1);
        dp[0] = 1;

        for (int i = 1; i < envelopes.size(); ++i) {
            for (int j = 0; j < i; ++j) {
                if (envelopes[j].front() < envelopes[i].front() && envelopes[j].back() < envelopes[i].back()) {
                    dp[i] = std::max(dp[i], dp[j] + 1);
                }
            }

            res = std::max(res, dp[i]);
        }

        return res;
    }
};
```

### [931. Minimum Falling Path Sum](https://leetcode.com/problems/minimum-falling-path-sum/)

```cpp
class Solution {
private:
    struct PairHash {
        template <class T1, class T2>
        std::size_t operator () (const std::pair<T1,T2> &p) const {
            auto h1 = std::hash<T1>{}(p.first);
            auto h2 = std::hash<T2>{}(p.second);
            return h1 ^ (h2 << 1);
        }
    };

    std::unordered_map<std::pair<int, int>, int, PairHash> memo;

    int dp(vector<vector<int>>& matrix, int i, int j) {
        if (memo.count({i, j})) {
            return memo[{i, j}];
        }

        if (i < 0 || i >= matrix.size() ||
            j < 0 || j >= matrix[0].size()) {
            return 1e9;
        }

        int res = 0;
        if (i == 0) {
            res = matrix[0][j];
        } else {
            res = std::min({dp(matrix, i - 1, j - 1), dp(matrix, i - 1, j), dp(matrix, i - 1, j + 1)}) + matrix[i][j];
        }

        memo[{i, j}] = res;

        return res;
    }

public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        // edge case
        if (matrix.empty() || matrix[0].empty()) return -10001;

        int res = 1e9;
        for (int j = 0; j < matrix[0].size(); ++j) {
            res = std::min(res, dp(matrix, matrix.size() - 1, j));
        }

        return res;
    }
};
```

```cpp
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        // edge case
        if (matrix.empty() || matrix.size() != matrix[0].size()) return 0;

        const int n = matrix.size();
        std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));
        dp[0] = matrix[0];

        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int left = (j == 0) ? 1e9 : dp[i - 1][j - 1];
                int mid = dp[i - 1][j];
                int right = (j == n - 1) ? 1e9 : dp[i - 1][j + 1];

                dp[i][j] = matrix[i][j] + std::min({left, mid, right});
            }
        }

        return *std::min_element(dp[n - 1].begin(), dp[n - 1].end());
    }
};

/*
dp[i][j] = matrix[i][j] + std::min(dp[i - 1][j - 1], dp[i - 1][j], dp[i - 1][j + 1])
Time Complexity: O(n*n)
Space Complexity: O(n*n) -> O(n) if change dp[i][j] to prevRow[j]
*/
```

### [1289. Minimum Falling Path Sum II](https://leetcode.com/problems/minimum-falling-path-sum-ii/)

#### tag - prevFirstMin, prevFirstMinCol, prevSecondMin

```cpp
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid.size() != grid[0].size()) return -1e9;

        const int n = grid.size();

        std::vector<int> dp = grid[0];

        for (int i = 1; i < n; ++i) {
            int prevFirstMin = 1e9;
            int prevFirstMinCol = 1e9;
            int prevSecondMin = 1e9;

            for (int j = 0; j < n; ++j) {
                if (dp[j] < prevFirstMin) {
                    prevSecondMin = prevFirstMin;
                    prevFirstMin = dp[j];
                    prevFirstMinCol = j;
                } else if (dp[j] < prevSecondMin) {
                    prevSecondMin = dp[j];
                }
            }

            for (int j = 0; j < n; ++j) {
                int prevMin = 1e9;
                if (j == prevFirstMinCol) {
                    prevMin = prevSecondMin;
                } else {
                    prevMin = prevFirstMin;
                }

                dp[j] = grid[i][j] + prevMin;
            }
        }

        return *std::min_element(dp.begin(), dp.end());
    }
};

/*
dp[i][j] = grid[i][j] + std::min(dp[i - 1][k]) where k != j
Time Complexity: O(n*n)
Space Complexity: O(n)
*/
```

### [139. Word Break](https://leetcode.com/problems/word-break/)

#### tag - 注意 dp[0] = true; 注意 i 的定义，for (int i = 0; i <= s.size(); ++i)

```cpp
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        // edge case
        if (s.empty() || wordDict.empty()) {
            return false;
        }
        
        const int n = s.size();

        std::unordered_set<std::string> words(wordDict.begin(), wordDict.end());

        // define dp table
        // dp[i] represents if s[0...i - 1] can be segmented into a space-separated sequence of one or more dictionary words
        // dp[i] = (dp[j] == true && wordDict.count(s.substr(i, i - j)))
        std::vector<bool> dp(n + 1, false);

        // initialize dp table
        dp[0] = true;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                dp[i] = (dp[j] && words.count(s.substr(j, i - j)));
                if (dp[i]) {
                    break;
                }
            }
        }

        return dp[n];
    }
};

/*
Time Complexity: O(n*n*n)
Space Complexity: O(n)
*/
```

```cpp
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        // edge case
        if (s.empty() || wordDict.empty()) return false;

        // dp[i] represents if s[0:i] (left close, right open interval) can be segmented into a space-separated sequence of one or more dictionary words
        // dp[i] = (dp[j] == true && dp[j, i] in dict)
        std::vector<bool> dp(s.size() + 1, false);
        dp[0] = true;

        const std::unordered_set<std::string> dict(wordDict.begin(), wordDict.end());

        for (int i =1; i <= s.size(); ++i) {
            for (const auto& word : wordDict) {
                const auto len = word.size();
                if (i >= len && dp[i - len] && s.compare(i - len, len, word) == 0) {
                    dp[i] = true;
                    break;
                } 
            }
        }

        return dp[s.size()];
    }
};

/*
Time Complexity: O(n*wordDict.size()*word.size()) where word.size() represents average word size
Space Complexity: O(n)
*/
```

### [72. Edit Distance](https://leetcode.com/problems/edit-distance/)

#### tag - dp[i][j] represents the minimum number of operations required to convert word1[0:i] (left open, right close interval) to word2[0:j]

```cpp
class Solution {
public:
    int minDistance(string word1, string word2) {
        const int m = word1.size();
        const int n = word2.size();
        // edge case
        if (word1.empty()) return n;
        if (word2.empty()) return m;

        // dp[i][j] represents the minimum number of operations required to convert word1[0:i] (left open, right close interval) to word2[0:j]
        std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
        // base case
        for (int i = 0; i <= m; ++i) {
            dp[i][0] = i;
        }
        for (int j = 0; j <= n; ++j) {
            dp[0][j] = j;
        }

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    // insert: dp[i][j - 1] + 1
                    // delete: dp[i - 1][j] + 1
                    // replace: dp[i - 1][j - 1] + 1
                    dp[i][j] = std::min({dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1]}) + 1;
                }
            }
        }

        return dp[m][n];
    }
};

/*
Time Complexity: O(m * n)
Space Complexity: O(m * n)
*/

// Example: "ca" -> "cat": first convert "ca" to "ca" with dp[2][2],
// then insert 't', so the total cost is dp[i][j - 1] + 1.
// dp[2][3] = dp[2][2] + 1;
```

### [53. Maximum Subarray](https://leetcode.com/problems/maximum-subarray/)

#### tag - dp[i] represents the largest sum of a subarray ending at nums[i]

```cpp
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // edge case
        if (nums.empty()) return -1e9;
        if (nums.size() == 1) return nums[0];

        // dp[i] represents the largest sum of a subarray ending at nums[i]
        std::vector<int> dp(nums.size(), -1e9);
        // base case
        dp[0] = nums[0];

        for (int i = 1; i < nums.size(); ++i) {
            dp[i] = std::max({nums[i], dp[i - 1] + nums[i]});
        }

        return *std::max_element(dp.begin(), dp.end());
    }
};

/*
nums = [-2,1,-1,-3,4]
dp = [-2,1,0,-3,4]
dp[0] = -2
dp[1] = 1
dp[2] = 0
dp[3] = -3
dp[4] = 4

dp[i] = std::max({nums[i], dp[i - 1] + nums[i]})
*/

/*
Time Complexity: O(n), where n represents nums.size()
Space Complexity: O(n)
*/
```

```cpp
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // edge case
        if (nums.empty()) return INT_MIN;
        if (nums.size() == 1) return nums[0];

        std::vector<int> preSum(nums.size() + 1, 0);
        for (int i = 1; i <= nums.size(); ++i) {
            preSum[i] = preSum[i - 1] + nums[i - 1];
        }

        int res = INT_MIN;
        int minVal = INT_MAX;

        for (int i = 1; i <= nums.size(); ++i) {
            minVal = std::min(minVal, preSum[i - 1]);
            res = std::max(res, preSum[i] - minVal);
        }

        return res;
    }
};
```

### [1143. Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/)

#### tag - dp[i][j] represents the length of the longest common subsequence between text1[0...i-1] and text2[0...j-1]

```cpp
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        // edge case
        if (text1.empty() || text2.empty()) return 0;

        const int m = text1.size();
        const int n = text2.size();
        // dp[i][j] represents the length of the longest common subsequence
        // between text1[0...i-1] and text2[0...j-1]
        std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = std::max(dp[i][j - 1], dp[i - 1][j]);
                }
            }
        }

        return dp[m][n];
    }
};

/*
Time Complexity: O(m*n)
Space Complexity: O(m*n)
*/

/*
text1 = "abcde", text2 = "ace" 

text1 = "abcd", text2 = "ac" 
if (text1[i - 1] == text2[j - 1])
dp[4][2] = 2
dp[5][3] = dp[4][2] + 1

dp[0][0] = 0, dp[0][1] = 0, dp[0][2] = 0, dp[0][3] = 0
dp[1][0] = 0, dp[1][1] = 1, dp[1][2] = 1, dp[1][3] = 1
dp[2][0] = 0, dp[2][1] = 1, dp[2][2] = 1, dp[2][3] = 1
dp[3][0] = 0, dp[3][1] = 1, dp[3][2] = 2, dp[3][3] = 2
dp[4][0] = 0, dp[4][1] = 1, dp[4][2] = 2, dp[4][3] = 2
dp[5][0] = 0, dp[5][1] = 1, dp[5][2] = 2, dp[5][3] = 3
*/
```

### [583. Delete Operation for Two Strings](https://leetcode.com/problems/delete-operation-for-two-strings/)

```cpp
class Solution {
public:
    int minDistance(string word1, string word2) {
        const int m = word1.size();
        const int n = word2.size();
        // edge case
        if (word1.empty()) return n;
        if (word2.empty()) return m;

        // dp[i][j] represents the minimum number of steps required to make word1[0...i - 1] and word2[0...j - 1] the same
        std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
        for (int i = 1; i <= m; ++i) {
            dp[i][0] = i;
        }
        for (int j = 1; j <= n; ++j) {
            dp[0][j] = j;
        }

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = std::min(dp[i - 1][j], dp[i][j - 1]) + 1;
                }
            }
        }

        return dp[m][n];
    }
};

/*
Time Complexity: O(m*n)
Space Complexity: O(m*n)
*/

/*
word1 = "", word2 = "etco"
dp[0][4] = 4

word1 = "sea", word2 = "eat"

word1 = "se", word2 = "e"
word1 = "sea", word2 = "ea"

if (word1[i - 1] == word2[j - 1]) {
    dp[i][j] = dp[i - 1][j - 1];
} else {
    dp[i][j] = std::min(dp[i - 1][j], dp[i][j - 1]) + 1;
}
*/
```

### [712. Minimum ASCII Delete Sum for Two Strings](https://leetcode.com/problems/minimum-ascii-delete-sum-for-two-strings/)

```cpp
class Solution {
public:
    int minimumDeleteSum(string s1, string s2) {
        const int m = s1.size();
        const int n = s2.size();

        // dp[i][j] represents the lowest ASCII sum of deleted characters to make word1[0...i - 1] and word2[0...j - 1] equal
        std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
        for (int i = 1; i <= m; ++i) {
            dp[i][0] = dp[i - 1][0] + static_cast<int>(s1[i - 1]);
        }
        for (int j = 1; j <= n; ++j) {
            dp[0][j] = dp[0][j - 1] + static_cast<int>(s2[j - 1]);
        }

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = std::min(dp[i - 1][j] + static_cast<int>(s1[i - 1]), dp[i][j - 1] + static_cast<int>(s2[j - 1]));
                }
            }
        }

        return dp[m][n];
    }
};

/*
Time Complexity: O(m*n)
Space Complexity: O(m*n)
*/
```

### [516. Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/)

#### tag - dp[i][j] represents the longest palindromic subsequence's length in s[i...j]

#### tag

2.1 涉及两个字符串/数组的场景，dp 数组的定义如下：
在子数组 arr1[0..i] 和子数组 arr2[0..j] 中，我们要求的子序列长度为 dp[i][j]。
2.2 只涉及一个字符串/数组的场景，dp 数组的定义如下：
在子数组 array[i..j] 中，我们要求的子序列的长度为 dp[i][j]。

```cpp
class Solution {
public:
    int longestPalindromeSubseq(string s) {
        // edge case
        if (s.empty()) return 0;

        const int n = s.size();
        // dp[i][j] represents the longest palindromic subsequence's length in s[i...j]
        std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));
        // intial dp table
        for (int i = 0; i < n;  ++i) {
            dp[i][i] = 1;
        }

        for (int i = n - 1; i >= 0; --i) {
            for (int j = i + 1; j < n; ++j) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = std::max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1];
    }
};

/*
Time Complexity: O(n*n)
Space Complexity: O(n*n)
*/
```

### [1312. Minimum Insertion Steps to Make a String Palindrome](https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/)

```cpp
class Solution {
public:
    int minInsertions(string s) {
        // edge case
        if (s.empty()) return 0;

        const int n = s.size();
        // dp[i][j] represents the minimum number of steps to make s[i...j] (left close, right close interval) palindrome
        std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));
        
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i + 1; j < n; ++j) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = std::min(dp[i + 1][j], dp[i][j - 1]) + 1;
                }
            }
        }

        return dp[0][n - 1];
    }
};

/*
Time Complexity: O(n*n)
Space Complexity: O(n*n)
*/
```

### [416. Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/)

#### tag - 超难理解，得多做做，或者做 mock interview 理解一下

```cpp
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        // edge case
        if (nums.empty()) return false;

        const int n = nums.size();
        int sum = std::accumulate(nums.begin(), nums.end(), 0);
        if (sum % 2 != 0) return false;
        sum /= 2;

        // dp[i][j] represents whether we can select a subset nums[0...i - 1] to get a sum of j
        std::vector<std::vector<bool>> dp(n + 1, std::vector<bool>(sum + 1, false));
        // intial dp table
        for (int i = 0; i <= n; ++i) {
            dp[i][0] = true;
        }

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= sum; ++j) {
                if (nums[i - 1] > j) {
                    dp[i][j] = dp[i - 1][j];
                } else {
                    dp[i][j] = dp[i - 1][j] || dp[i - 1][j - nums[i - 1]];
                }
            }
        }
        
        return dp[n][sum];
    }
};

/*
Time Complexity: O(n*sum)
Space Complexity: O(n*sum)
*/

/*
nums = [1,5,11,5]
sum = 22
*/
```

### [518. Coin Change II](https://leetcode.com/problems/coin-change-ii/)

#### tag - 和上一题不一样，这一题用 dp[i][j - coins[i - 1]]，仔细思考其中的区别

```cpp
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        // edge case
        if (amount < 0 || coins.empty()) return 0;
        
        const int n = coins.size();
        // dp[i][j] means the number of combinations of coins[0...i - 1] that make up that j
        std::vector<std::vector<unsigned int>> dp(n + 1, std::vector<unsigned int>(amount + 1, 0));
        // dp table intial
        for (int i = 0; i <= n; ++i) {
            dp[i][0] = 1;
        }

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= amount; ++j) {
                if (j < coins[i - 1]) {
                    dp[i][j] = dp[i - 1][j];
                } else {
                    dp[i][j] = dp[i - 1][j] + dp[i][j - coins[i - 1]];
                }
            }
        }
    
        return dp[n][amount];
    }
};

/*
Time Complexity: O(n*amount)
Space Complexity: O(n*amount)
*/
```

### [494. Target Sum](https://leetcode.com/problems/target-sum/)

#### tag - 先把这题转换成找 subset 的问题，然后注意这题 j 是从 0 开始的，只要 j=0 是需要被普通状态转移处理的合法状态，并且转移过程中所有数组访问都合法、所有依赖状态都已经算好，就可以从 0 开始

```cpp
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        // edge case
        if (nums.empty()) return 0;
        const int sum = std::accumulate(nums.begin(), nums.end(), 0);
        if (target > sum || target < -sum || (target + sum) % 2 != 0) return 0;

        const int n = nums.size();
        const int newTarget = (target + sum) / 2;

        // dp[i][j] represents the number of different subset from nums[0...i - 1], which its sum is j
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(newTarget + 1, 0));
        // intial dp table
        dp[0][0] = 1;

        for (int i = 1; i <= n; ++i) {
            // start j from 0 if dp[i][0] is a valid state that needs normal transition and all referenced states are valid and already computed
            for (int j = 0; j <= newTarget; ++j) {
                // dp state transition
                if (nums[i - 1] > j) {
                    dp[i][j] = dp[i - 1][j];
                } else {
                    dp[i][j] = dp[i - 1][j] + dp[i - 1][j - nums[i - 1]];
                }
            }
        }

        return dp[n][newTarget];
    }
};

/*
Time Complexity: O(n*newTarget)
Space Complexity: O(n*newTarget)

A means every  nums with symbol '+' subset of nums, B means every  nums with symbol '-' subset of nums
sum(A) - sum(B) = target
sum(A) = target + sum(B)
sum(A) + sum(A) = target + sum(B) + sum(A)
2 * sum(A) = target + sum(nums)
sum(A) = (target + sum(nums)) / 2
so right now the question is find a subset that its sum is (target + sum(nums)) / 2

define a dp table
dp[i][j] represents the number of different subset from nums[0...i - 1], which its sum is j
std::vector<std::vector<int>> dp(n + 1, std::vector<int>(newTarget + 1, 0));

intial dp table
dp[0][0] = 1;

dp state transition
if (nums[i - 1] > j) {
    dp[i][j] = dp[i - 1][j];
} else {
    dp[i][j] = dp[i - 1][j] + dp[i - 1][j - nums[i - 1]];
}
*/
```

#### recursion solution

```cpp
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        // edge case
        if (nums.empty()) return 0;
        const int sum = std::accumulate(nums.begin(), nums.end(), 0);
        if (target > sum || target < -sum || (target + sum) % 2 != 0) return 0;

        int res = 0;
        backtrack(nums, target, 0, 0, res);

        return res;
    }

    void backtrack(const std::vector<int>& nums, const int target, int startIndex, int sum, int& res) {
        // collect result
        if (startIndex == nums.size()) {
            if (sum == target) {
                ++res;
            }
            return;
        }

        // make decision of '+'
        sum += nums[startIndex];

        backtrack(nums, target, startIndex + 1, sum, res);

        // cancel decision
        sum -= nums[startIndex];

        // make decision of '-'
        sum -= nums[startIndex];

        backtrack(nums, target, startIndex + 1, sum, res);

        // cancel decision
        sum += nums[startIndex];
    }
};

/*
Time Complexity: O(2^n), due to the number of the nodes in the binary tree, since each number has two choices '+' and '-'
Space Complexity: O(n), due to the height of the recursion stack
*/
```

### [64. Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/)

```cpp
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }

        const int m = grid.size();
        const int n = grid[0].size();

        // define dp table
        // dp[i][j] represents a minimal sum path from top left to bottom right, where grid[i][j] is bottom right
        std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));

        // initialize dp table
        dp[0][0] = grid[0][0];

        for (int i = 1; i < m; ++i) {
            dp[i][0] = dp[i - 1][0] + grid[i][0];
        }

        for (int j = 1; j < n; ++j) {
            dp[0][j] = dp[0][j - 1] + grid[0][j];
        }

        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = std::min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
            }
        }

        return dp[m - 1][n - 1];
    }
};
```

#### Dijkstra

```cpp
class Solution {
private:
    std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {1, 0},
    };

public:
    int minPathSum(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }

        const int m = grid.size();
        const int n = grid[0].size();

        // <num, i, j>
        using Node = std::tuple<int, int, int>;
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
        std::vector<std::vector<int>> dist(m, std::vector<int>(n, INT_MAX));

        pq.push({grid[0][0], 0, 0});
        dist[0][0] = grid[0][0];

        while (!pq.empty()) {
            auto [curDist, i, j] = pq.top();
            pq.pop();

            if (curDist > dist[i][j]) {
                continue;
            }

            if (i == m - 1 && j == n - 1) {
                return curDist;
            }

            for (const auto& [dx, dy] : directions) {
                auto x = i + dx;
                auto y = j + dy;

                if (x < 0 || x >= m 
                    || y < 0 || y >= n) {
                    continue;
                }

                auto newDist = curDist + grid[x][y];
                if (newDist < dist[x][y]) {
                    pq.push({newDist, x, y});
                    dist[x][y] = newDist;
                }
            }
        }

        return 0;
    }
};
```

### [55. Jump Game](https://leetcode.com/problems/jump-game/)

```cpp
class Solution {
public:
    bool canJump(vector<int>& nums) {
        // edge case
        if (nums.empty()) return false;

        int maxReach = 0;
        for (int i = 0; i < nums.size(); ++i) {
            if (maxReach < i) return false;

            maxReach = std::max(maxReach, i + nums[i]);

            if (maxReach >= nums.size() - 1) return true;
        }

        return false;
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(1)
*/
```

### [45. Jump Game II](https://leetcode.com/problems/jump-game-ii/)

#### greedy

```cpp
class Solution {
public:
    int jump(vector<int>& nums) {
        // edge case
        if (nums.size() <= 1) return 0;

        int maxReach = 0;
        int currentEnd = 0;
        int res = 0;

        for (int i = 0; i < nums.size(); ++i) {
            if (maxReach < i) return 0;

            maxReach = std::max(maxReach, i + nums[i]);

            if (i == currentEnd) {
                ++res;
                currentEnd = maxReach;
            }

            if (currentEnd >= nums.size() - 1) {
                return res;
            }
        }

        return 0;
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(1)
*/
```

#### dp table

```cpp
class Solution {
public:
    int jump(vector<int>& nums) {
        // edge case
        const int n = nums.size();
        if (n <= 1) return 0;

        const int INF = 1e9;

        // define dp table
        // dp[i] represents the minimum number of jumps to reach index i
        std::vector<int> dp(n, INF);

        // initial dp table
        dp[0] = 0;

        // dp state transition
        for (int i = 1; i < n; ++i) {
            for (int j = i - 1; j >= 0; --j) {
                if (j + nums[j] >= i) {
                    dp[i] = std::min(dp[i], dp[j] + 1);
                }
            }
        }
        
        return dp[n - 1] == INF ? 0 : dp[n - 1];
    }
};

/*
Time Complexity: O(n^2)
Space Complexity: O(n)

define dp table
dp[i] represents the minimum number of jumps to reach index i

initial dp table
dp[0] = 0;

dp state transition
for (int j = i - 1; j >= 0; --j) {
    if (j + nums[j] >= i) {
        dp[i] = std::min(dp[i], dp[j] + 1);
    }
}
*/
```

### [134. Gas Station](https://leetcode.com/problems/gas-station/)

#### brute force, Time Limit Exceeded

```cpp
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        // edge case
        if (gas.empty() || cost.empty() || gas.size() != cost.size()) return -1;

        const int n = gas.size();
        
        for (int start = 0; start < n; ++start) {
            int tank = 0;
            for (int step = 0; step < n; ++step) {
                int i = (start + step) % n;
                tank += gas[i] - cost[i];
                if (tank < 0) {
                    break;
                }
            }
            if (tank >= 0) {
                return start;
            }
        }

        return -1;
    }
};

/*
Time Complexity: O(n^2)
Space Complexity: O(1)
*/
```

#### greedy

```cpp

```

### [1701. Average Waiting Time](https://leetcode.com/problems/average-waiting-time/)

```cpp
class Solution {
public:
    double averageWaitingTime(vector<vector<int>>& customers) {
        // edge case
        if (customers.empty()) return 0;

        long long totalWaitingTime = 0;
        long long prevOrderFinishTime = 0;

        for (const auto& customer : customers) {
            int arrivalTime = customer.front();
            int prepareTime = customer.back();

            long long waitingTime = 0;
            if (arrivalTime > prevOrderFinishTime) {
                waitingTime = prepareTime;
            } else {
                waitingTime = prevOrderFinishTime + prepareTime - arrivalTime;
            }
            totalWaitingTime += waitingTime;
            prevOrderFinishTime = arrivalTime + waitingTime;
        }

        double res = static_cast<double>(totalWaitingTime) / customers.size();

        return res;
    }
};

/*
Time Complexity: O(n), where n is customers.size()
Space Complexity: O(1)
*/
```

### [773. Sliding Puzzle](https://leetcode.com/problems/sliding-puzzle/)

```cpp
class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        // edge case
        if (board.size() != 2 || board[0].size() != 3) {
            return -1;
        }

        std::string start;
        for (const auto& row : board) {
            for (const int num : row) {
                start += std::to_string(num);
            }
        }

        static const std::string target = "123450";

        if (start == target) return 0;

        // The positions that zero can swap with.
        std::vector<std::vector<int>> neighbors = {
            {1, 3},        // 0
            {0, 2, 4},     // 1
            {1, 5},        // 2
            {0, 4},        // 3
            {1, 3, 5},     // 4
            {2, 4}         // 5
        };

        std::queue<std::string> q;
        std::unordered_set<std::string> visited;

        q.push(start);
        visited.insert(start);

        int steps = 0;

        while (!q.empty()) {
            int size = q.size();

            for (int i = 0; i < size; ++i) {
                std::string current = q.front();
                q.pop();

                if (current == target) {
                    return steps;
                }

                int zeroPos = current.find('0');

                for (int nextPos : neighbors[zeroPos]) {
                    std::string next = current;

                    std::swap(next[zeroPos], next[nextPos]);

                    if (visited.count(next)) {
                        continue;
                    }

                    visited.insert(next);
                    q.push(next);
                }
            }

            ++steps;
        }

        return -1;
    }
};
```

### [752. Open the Lock](https://leetcode.com/problems/open-the-lock/)

```cpp
class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        // edge case
        if (target.size() != 4) {
            return -1;
        }

        std::string start = "0000";

        std::queue<std::string> q;
        std::unordered_set<std::string> visited;
        q.push(start);
        visited.insert(start);

        std::unordered_set<std::string> deadendsSet(deadends.begin(), deadends.end());
        if (deadendsSet.count(start)) {
            return -1;
        }

        int steps = 0;

        while (!q.empty()) {
            int size = q.size();

            for (int i = 0; i < size; ++i) {
                auto current = q.front();
                q.pop();

                if (current == target) {
                    return steps;
                }

                // current has 8 options
                auto options = generateAllOptions(current);

                for (const auto& next : options) {
                    if (visited.count(next)) {
                        continue;
                    }

                    if (deadendsSet.count(next)) {
                        continue;
                    }

                    visited.insert(next);
                    q.push(next);
                }
            }

            ++steps;
        }

        return -1;
    }

private:
    std::vector<std::string> generateAllOptions(const std::string& current) {
        std::vector<std::string> options;

        for (int i = 0; i < current.size(); ++i) {
            char ch = current[i];
            char up;
            char down;
            if (ch == '0') {
                up = '1';
                down = '9';
            } else if (ch == '9') {
                up = '0';
                down = '8';
            } else {
                up = ch + 1;
                down = ch - 1;
            }

            std::string option = current;
            option.replace(i, 1, 1, up);
            options.push_back(option);
            option.replace(i, 1, 1, down);
            options.push_back(option);
        }

        return options;
    }
};

/*
Time Complexity: O(10^4 * 8 * 4) = O(10^4), where 8 * 4 to generateAllOptions
Space Complexity: O(10^4)
*/
```

### [919. Complete Binary Tree Inserter](https://leetcode.com/problems/complete-binary-tree-inserter/)

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class CBTInserter {
private:
    TreeNode* root;
    std::queue<TreeNode*> q;

public:
    CBTInserter(TreeNode* root) {
        this->root = root;

        // bfs: put all nodes that don't have two children into q
        std::queue<TreeNode*> bfs;
        bfs.push(root);

        while (!bfs.empty()) {
            TreeNode* node = bfs.front();
            bfs.pop();

            if (node->left) {
                bfs.push(node->left);
            }

            if (node->right) {
                bfs.push(node->right);
            }

            if (!node->left || !node->right) {
                q.push(node);
            }
        }
    }
    
    int insert(int val) {
        auto parent = q.front();
        auto newNode = new TreeNode(val);

        if (!parent->left) {
            parent->left = newNode;
        } else if (!parent->right) {
            parent->right = newNode;

            q.pop();
        }

        q.push(newNode);
        return parent->val;
    }
    
    TreeNode* get_root() {
        return root;
    }
};

/**
 * Your CBTInserter object will be instantiated and called as such:
 * CBTInserter* obj = new CBTInserter(root);
 * int param_1 = obj->insert(val);
 * TreeNode* param_2 = obj->get_root();
 */
```

### [310. Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/)

#### TLE

```cpp
class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        // edge case
        if (n < 1) return {};
        else if (edges.size() != n - 1) return {};
        else if (n == 1 && edges.empty()) return {0};

        std::vector<std::vector<int>> graph(n);
        for (const auto& edge : edges) {
            int k = edge.front();
            int v = edge.back();

            graph[k].push_back(v);
            graph[v].push_back(k);
        }

        std::unordered_map<int, int> steps; // key: index, value: step
        int minStep = INT_MAX;

        for (int i = 0; i < n; ++i) {
            std::queue<int> q;
            std::unordered_set<int> visited;
            q.push(i);
            visited.insert(i);

            int step = -1;

            while (!q.empty()) {
                int size = q.size();

                while (size--) {
                    auto current = q.front();
                    q.pop();

                    for (const auto& node : graph[current]) {
                        if (visited.count(node)) {
                            continue;
                        }

                        visited.insert(node);
                        q.push(node);
                    }
                }

                ++step;
            }

            minStep = std::min(minStep, step);
            steps[i] = step;
        }

        std::vector<int> res;

        for (int i = 0; i < n; ++i) {
            if (steps[i] == minStep) {
                res.push_back(i);
            }
        }

        return res;
    }
};
```

#### tag - 很好的练习图的概念的题，得多看看这道题

```cpp
class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        // edge case
        if (n < 1) return {};
        else if (edges.size() != n - 1) return {};
        else if (n == 1 && edges.empty()) return {0};

        std::vector<std::vector<int>> graph(n);
        std::vector<int> degree(n, 0);
        for (const auto& edge : edges) {
            int k = edge.front();
            int v = edge.back();

            graph[k].push_back(v);
            graph[v].push_back(k);

            degree[k]++;
            degree[v]++;
        }

        std::queue<int> leaves;
        for (int i = 0; i < degree.size(); ++i) {
            if (degree[i] == 1) {
                leaves.push(i);
            }
        }

        int remainingNodes = n;
        while (remainingNodes > 2) {
            int leavesSize = leaves.size();
            remainingNodes -= leavesSize;

            while (leavesSize--) {
                auto current = leaves.front();
                leaves.pop();

                for (const auto neighbor : graph[current]) {
                    --degree[neighbor];
                    if (degree[neighbor] == 1) {
                        leaves.push(neighbor);
                    }
                }
            }
        }

        std::vector<int> res;
        while (!leaves.empty()) {
            res.push_back(leaves.front());
            leaves.pop();
        }

        return res;
    }
};
```

### [841. Keys and Rooms](https://leetcode.com/problems/keys-and-rooms/)

```cpp
class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        // edge case
        if (rooms.empty()) return false;
        else if (rooms.size() == 1) return true;

        std::queue<int> q;
        std::vector<bool> visited(rooms.size(), false);
        q.push(0);
        visited[0] = true;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto current = q.front();
                q.pop();

                for (const auto room : rooms[current]) {
                    if (visited[room]) {
                        continue;
                    }

                    q.push(room);
                    visited[room] = true;
                }
            }
        }

        for (const auto isVisited : visited) {
            if (!isVisited) {
                return false;
            }
        }

        return true;
    }
};
```

### [1306. Jump Game III](https://leetcode.com/problems/jump-game-iii/)

```cpp
class Solution {
public:
    bool canReach(vector<int>& arr, int start) {
        // edge case
        if (arr.empty() || start < 0 || start >= arr.size()) return false;

        if (arr[start] == 0) return true;

        std::queue<int> q;
        std::unordered_set<int> visited;
        q.push(start);
        visited.insert(start);

        while (!q.empty()) {
            auto current = q.front();
            q.pop();

            for (const auto option : {current - arr[current], current + arr[current]}) {
                if (option < 0 || option >= arr.size()) {
                    continue;
                }

                if (visited.count(option)) {
                    continue;
                }

                if (arr[option] == 0) return true;

                q.push(option);
                visited.insert(option);
            }
        }

        return false;
    }
};

/*
Time Complexity: O(n), where n is arr.size()
Space Complexity: O(n), where n is arr.size()
*/
```

### [433. Minimum Genetic Mutation](https://leetcode.com/problems/minimum-genetic-mutation/)

#### normal version

```cpp
class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        // edge case
        if (startGene.size() != 8 || endGene.size() != 8) return -1;
        else if (startGene == endGene) return 0;

        std::unordered_set<std::string> valid(bank.begin(), bank.end());
        std::queue<std::string> q;
        std::unordered_set<std::string> visited;
        q.push(startGene);
        visited.insert(startGene);

        int steps = 0;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto current = q.front();
                q.pop();

                auto options = generateAllOptions(current, valid);
                for (const auto& option : options) {
                    if (visited.count(option)) {
                        continue;
                    }
                    
                    if (option == endGene) {
                        return ++steps;
                    }
                    
                    q.push(option);
                    visited.insert(option);
                }
            }

            ++steps;
        }

        return -1;
    }

private:
    std::vector<std::string> generateAllOptions(const std::string& gene, const std::unordered_set<std::string>& valid) {
        std::vector<std::string> options;

        for (int i = 0; i < gene.size(); ++i) {
            std::vector<char> choices = {'A', 'C', 'G', 'T'};
            for (const auto choice : choices) {
                if (choice == gene[i]) {
                    continue;
                }
                std::string option = gene;
                option.replace(i, 1, 1, choice);
                if (!valid.count(option)) {
                    continue;
                }
                options.push_back(option);
            }
        }

        return options;
    }
};

/*
N: Number of genes in bank
L: Length of each gene (8)
K: Number of possible characters (4)

Time Complexity: O(N * K * L^2)
- BFS processes each gene at most once due to the visited set.
- generateAllOptions takes O(K * L^2) time per gene.
- Since L = 8 and K = 4 are constants, the overall
  time complexity simplifies to O(N).

Space Complexity: O(N * L + K * L^2)
- valid, queue, and visited each require O(N * L) space.
- generateAllOptions requires O(K * L^2) temporary space.
- Since L and K are constants, the overall
  space complexity simplifies to O(N).
*/
```

#### better version

```cpp
class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        // edge case
        if (startGene.size() != 8 || endGene.size() != 8) return -1;
        else if (startGene == endGene) return 0;

        std::unordered_set<std::string> valid(bank.begin(), bank.end());
        std::queue<std::string> q;
        q.push(startGene);
        valid.erase(startGene);

        int steps = 0;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto current = q.front();
                q.pop();

                std::vector<char> choices = {'A', 'C', 'G', 'T'};
                for (int i = 0; i < 8; ++i) {
                    auto origin = current[i];

                    for (const auto choice : choices) {
                        if (current[i] == choice) {
                            continue;
                        }

                        current[i] = choice;

                        if (!valid.count(current)) {
                            continue;
                        }

                        if (current == endGene) {
                            return ++steps;
                        }

                        q.push(current);
                        valid.erase(current);
                    }

                    current[i] = origin;
                }
            }

            ++steps;
        }

        return -1;
    }
};

/*
N: Number of genes in bank
L: Length of each gene (8)
K: Number of possible characters (4)

Time Complexity: O(N * K * L^2)
- BFS processes each gene at most once because visited genes
  are immediately removed from the valid set.
- For each gene, we try K possible characters at L positions.
- Each unordered_set lookup and removal takes O(L) average
  time due to string hashing.
- Therefore, processing each gene takes O(K * L^2).
- Since L = 8 and K = 4 are constants, the overall
  time complexity simplifies to O(N).

Space Complexity: O(N * L + K)
- The valid set stores at most N genes, each of length L.
- The BFS queue stores at most O(N) genes, each of length L.
- The choices vector requires O(K) additional space.
- No separate visited set or neighbor list is needed.
- Since L and K are constants, the overall
  space complexity simplifies to O(N).
*/
```

### [1926. Nearest Exit from Entrance in Maze](https://leetcode.com/problems/nearest-exit-from-entrance-in-maze/)

```cpp
class Solution {
public:
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance) {
        // edge case
        if (maze.empty() || maze[0].empty() || entrance.size() != 2) {
            return -1;
        }

        const auto m = maze.size();
        const auto n = maze[0].size();
        const auto startRow = entrance.front();
        const auto startCol = entrance.back();
        if (startRow < 0 || startRow >= m || 
            startCol < 0 || startCol >= n || 
            maze[startRow][startCol] == '+') {
            return -1;
        }

        std::queue<std::pair<int, int>> q;
        std::vector<std::vector<bool>> visited(m, std::vector<bool>(n, false));
        q.push({startRow, startCol});
        visited[startRow][startCol] = true;

        int steps = 0;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto current = q.front();
                q.pop();

                auto options = generateAllOptions(maze, current);
                for (const auto& option : options) {
                    if (visited[option.first][option.second]) {
                        continue;
                    }

                    if (option.first == 0 || option.first == (m - 1) || 
                        option.second == 0 || option.second == (n - 1)) {
                        return ++steps;
                    }

                    q.push(option);
                    visited[option.first][option.second] = true;
                }
            }

            ++steps;
        }

        return -1;
    }

private:
    std::vector<std::pair<int, int>> generateAllOptions(const std::vector<std::vector<char>>& maze, const std::pair<int, int>& current) {
        std::vector<std::pair<int, int>> options;

        std::vector<std::pair<int, int>> directions = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

        const auto m = maze.size();
        const auto n = maze[0].size();
        for (const auto direction : directions) {
            std::pair<int, int> option = {current.first + direction.first, current.second + direction.second};
            if (option.first < 0 || option.first >= m || 
                option.second < 0 || option.second >= n || 
                maze[option.first][option.second] == '+') {
                continue;
            }
            options.push_back(option);
        }

        return options;
    }
};

/*
while (!q.empty()) needs to traverse m*n cells
K: 4 directions

Time Complexity: O(m * n * K)
Space Complexity: O(m * n)
*/
```

### [1091. Shortest Path in Binary Matrix](https://leetcode.com/problems/shortest-path-in-binary-matrix/)

#### tag - 相较于前面的代码，这题直接检查 current 比较好，因为有可能第一个 current 就是返回点，或者在 探索邻居节点（push 时） 一发现邻居是 (n-1, n-1)，就可以立刻 return path + 1; 终止！这能直接少走整整一层的 BFS 遍历。注意：只需额外在开头单独特判一下起点是否就是终点（即 $N=1$ 的情况）即可

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {1, 0},
        {1, 1},
        {1, -1},
        {-1, 0},
        {-1, 1},
        {-1, -1},
        {0, 1},
        {0, -1},
    };

public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid.size() != grid[0].size() || grid[0][0] == 1) {
            return -1;
        }

        const int n = grid.size();

        std::queue<std::pair<int, int>> q;
        q.push({0, 0});
        grid[0][0] = 1;

        int path = 1;

        if (n == 1) {
            return path;
        }

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto [i, j] = q.front();
                q.pop();

                for (const auto& [dx, dy] : directions) {
                    int x = i + dx;
                    int y = j + dy;

                    if (x < 0 || x >= n ||
                        y < 0 || y >= n) {
                        continue;
                    }

                    if (grid[x][y] == 1) {
                        continue;
                    }

                    if (x == n - 1 && y == n - 1) {
                        return ++path;
                    }

                    q.push({x, y});
                    grid[x][y] = 1;
                }
            }

            ++path;
        }

        return -1;
    }
};

/*
Time Complexity: O(n * n)
Space Complexity: O(n * n)
*/
```

### [994. Rotting Oranges](https://leetcode.com/problems/rotting-oranges/)

#### tag - 多源广度优先搜索 (Multi-Source BFS)，多源点起点注入 (Multi-Source Injection)

```cpp
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) {
            return -1;
        }

        const int m = grid.size();
        const int n = grid[0].size();

        std::queue<std::pair<int, int>> q;

        for (int i = 0; i < m; ++i) {
            for(int j = 0; j < n; ++j) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                }
            }
        }

        static const std::vector<std::pair<int, int>> directions = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1}
        };

        int minutes = 0;

        while (!q.empty()) {
            auto size = q.size();
            bool isNewRotten = false;

            while (size--) {
                auto current = q.front();
                q.pop();

                for (const auto& direction : directions) {
                    std::pair<int, int> next = {current.first + direction.first, current.second + direction.second};

                    if (next.first < 0 || next.first >= m || next.second < 0 || next.second >= n) {
                        continue;
                    }

                    if (grid[next.first][next.second] == 0 || grid[next.first][next.second] == 2) {
                        continue;
                    }

                    isNewRotten = true;

                    q.push(next);
                    grid[next.first][next.second] = 2;
                }
            }

            if (isNewRotten) {
                ++minutes;
            }
        }

        for (int i = 0; i < m; ++i) {
            for(int j = 0; j < n; ++j) {
                if (grid[i][j] == 1) {
                    return -1;
                }
            }
        }

        return minutes;
    }
};

/*
Time Complexity: O(m*n*4) = O(m*n)
Space Complexity: O(m*n)
*/
```

### [2101. Detonate the Maximum Bombs](https://leetcode.com/problems/detonate-the-maximum-bombs/)

#### tag - 这题的 Time Complexity 是 O(n * n * n)，因为需要从每个 bomb 出发检测

```cpp
class Solution {
public:
    int maximumDetonation(vector<vector<int>>& bombs) {
        // edge case
        if (bombs.empty() || bombs[0].size() != 3) {
            return -1;
        }

        const int n = bombs.size();

        // build a directed graph
        std::vector<std::vector<int>> graph(n);    
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == j) {
                    continue;
                }

                long long dx = (long long)bombs[i][0] - bombs[j][0];
                long long dy = (long long)bombs[i][1] - bombs[j][1];
                long long r = bombs[i][2];

                if (dx * dx + dy * dy > r * r) {
                    continue;
                }

                graph[i].push_back(j);
            }
        }

        int res = 0;

        for (int i = 0; i < graph.size(); ++i) {
            int bombsNum = 0;
            std::queue<int> q;
            std::vector<bool> visited(n, false);
            q.push(i);
            visited[i] = true;

            while (!q.empty()) {
                auto size = q.size();
                bombsNum += size;

                while (size--) {
                    auto current = q.front();
                    q.pop();

                    for (const auto next : graph[current]) {
                        if (visited[next]) {
                            continue;
                        }

                        q.push(next);
                        visited[next] = true;
                    }
                }
            }

            res = std::max(res, bombsNum);
        }

        return res;
    }
};

/*
Time Complexity: O(n * n * n)
Space Complexity: O(n * n)
*/
```

### [542. 01 Matrix](https://leetcode.com/problems/01-matrix/)

#### TLE

```cpp
class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        // edge case
        if (mat.empty() || mat[0].empty()) return {};

        const int m = mat.size();
        const int n = mat[0].size();
        static const std::vector<std::pair<int, int>> directions = {
            {0, 1}, {0, -1}, {1, 0}, {-1, 0}
        };

        std::vector<std::vector<int>> res(m, std::vector<int>(n, 0));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] == 0) {
                    continue;
                }

                std::queue<std::pair<int, int>> q;
                std::vector<std::vector<bool>> visited(m, std::vector<bool>(n, false));
                q.push({i, j});
                visited[i][j] = true;

                int distance = 0;

                while (!q.empty()) {
                    auto size = q.size();

                    while (size--) {
                        auto current = q.front();
                        q.pop();

                        for (const auto& direction : directions) {
                            std::pair<int, int> next = {current.first + direction.first, current.second + direction.second};

                            if (next.first < 0 || next.first >= m || next.second < 0 || next.second >= n) {
                                continue;
                            }

                            if (visited[next.first][next.second]) {
                                continue;
                            }

                            if (mat[next.first][next.second] == 0) {
                                ++distance;
                                res[i][j] = distance;
                                break;
                            }

                            q.push({next.first, next.second});
                            visited[next.first][next.second] = true;
                        }

                        if (res[i][j] > 0) {
                            break;
                        }
                    }

                    if (res[i][j] > 0) {
                        break;
                    }

                    ++distance;
                }
            }
        }

        return res;
    }
};

/*
Time Complexity: O(m * n * m * n * 4) = O(m * n * m * n)
Space Complexity: O(m * n)
*/
```

#### tag - 不要从每个 1 出发寻找最近的 0，而是从所有 0 同时出发，多源广度优先搜索 (Multi-Source BFS)

```cpp
class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        // edge case
        if (mat.empty() || mat[0].empty()) return {};

        const int m = mat.size();
        const int n = mat[0].size();
        static const std::vector<std::pair<int, int>> directions = {
            {0, 1}, {0, -1}, {1, 0}, {-1, 0}
        };

        std::vector<std::vector<int>> res(m, std::vector<int>(n, 0));
        std::queue<std::pair<int, int>> q;
        std::vector<std::vector<bool>> visited(m, std::vector<bool>(n, false));
        int remainingNode = m * n;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] == 0) {
                    q.push({i, j});
                    visited[i][j] = true;
                    --remainingNode;

                    if (remainingNode == 0) {
                        return res;
                    }
                }
            }
        }

        int distance = 1;
        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto current = q.front();
                q.pop();

                for (const auto& direction : directions) {
                    std::pair<int, int> next = {current.first + direction.first, current.second + direction.second};

                    if (next.first < 0 || next.first >= m || next.second < 0 || next.second >= n) {
                        continue;
                    }

                    if (visited[next.first][next.second]) {
                        continue;
                    }

                    q.push({next.first, next.second});
                    visited[next.first][next.second] = true;

                    res[next.first][next.second] = distance;
                    --remainingNode;

                    if (remainingNode == 0) {
                        return res;
                    }
                }
            }

            ++distance;
        }

        return {};
    }
};

/*
Time Complexity: O (m * n * 4) = O (m * n)
Space Complexity: O(m * n)
*/
```

### [417. Pacific Atlantic Water Flow](https://leetcode.com/problems/pacific-atlantic-water-flow/)

#### tag - Multi-source BFS + Reverse BFS（多源 BFS + 反向 BFS）

```cpp
class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        // edge case
        if (heights.empty() || heights[0].empty()) {
            return {};
        }

        const int m = heights.size();
        const int n = heights[0].size();

        std::vector<std::vector<int>> res;
        std::vector<std::vector<bool>> intoPacific = bfs(heights, true);
        std::vector<std::vector<bool>> intoAtlantic = bfs(heights, false);

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (intoPacific[i][j] && intoAtlantic[i][j]) {
                    res.push_back({i, j});
                }
            }
        }
        
        return res;
    }

private:
    std::vector<std::vector<bool>> bfs(const vector<vector<int>>& heights, bool isPacific) {
        const int m = heights.size();
        const int n = heights[0].size();

        std::queue<std::pair<int, int>> q;
        std::vector<std::vector<bool>> res(m, std::vector<bool>(n, false));

        if (isPacific) {
            for (int i = 0; i < m; ++i) {
                q.push({i, 0});
                res[i][0] = true;
            }

            for (int i = 0; i < n; ++i) {
                q.push({0, i});
                res[0][i] = true;
            }
        } else {
            for (int i = 0; i < m; ++i) {
                q.push({i, n - 1});
                res[i][n - 1] = true;
            }

            for (int i = 0; i < n; ++i) {
                q.push({m - 1, i});
                res[m - 1][i] = true;
            }
        }

        static const std::vector<std::pair<int, int>> directions = {
            {0, 1}, {0, -1}, {1, 0}, {-1, 0}
        };

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto current = q.front();
                q.pop();

                for (const auto& direction : directions) {
                    std::pair<int, int> next = {current.first + direction.first, current.second + direction.second};

                    if (next.first < 0 || next.first >= m || next.second < 0 || next.second >= n) {
                        continue;
                    }

                    if (res[next.first][next.second]) {
                        continue;
                    }

                    if (heights[next.first][next.second] < heights[current.first][current.second]) {
                        continue;
                    }

                    q.push(next);
                    res[next.first][next.second] = true;
                }
            }
        }

        return res;
    }
};

/*
Time Complexity: O(m * n * 4) = O(m * n)
Space Complexity: O(m * n)
*/
```

### [2850. Minimum Moves to Spread Stones Over Grid](https://leetcode.com/problems/minimum-moves-to-spread-stones-over-grid/)

#### tag - 很难，但考的 companies 不多

```cpp
class Solution {
private:
    int minMove = INT_MAX;
    int move = 0;
    int emptyCount = 0;

public:
    int minimumMoves(vector<vector<int>>& grid) {
        vector<pair<int, int>> redundant;
        vector<pair<int, int>> empty;

        int m = grid.size(), n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] > 1) {
                    redundant.push_back({i, j});
                } else if (grid[i][j] == 0) {
                    empty.push_back({i, j});
                    emptyCount++;
                }
            }
        }

        backtrack(grid, redundant, empty);

        return minMove;
    }

private:
    void backtrack(vector<vector<int>>& grid, vector<pair<int, int>>& redundant, vector<pair<int, int>>& empty) {
        // collect result
        if (emptyCount == 0) {
            minMove = std::min(minMove, move);
            return;
        }

        for (auto r : redundant) {
            int srcX = r.first, srcY = r.second;
            if (grid[srcX][srcY] == 1) {
                continue;
            }

            for (auto e : empty) {
                int destX = e.first, destY = e.second;
                if (grid[destX][destY] != 0) {
                    continue;
                }

                int step = std::abs(srcX - destX) + std::abs(srcY - destY);
                
                // make decision
                grid[destX][destY] = 1;
                grid[srcX][srcY]--;
                move += step;
                emptyCount--;

                backtrack(grid, redundant, empty);

                // cancel decision
                grid[destX][destY] = 0;
                grid[srcX][srcY]++;
                move -= step;
                emptyCount++;
            }
        }
    }
};
```

### [721. Accounts Merge](https://leetcode.com/problems/accounts-merge/)

#### use unordered_multimap, Memory Limit Exceeded

```cpp
class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        // edge case
        if (accounts.empty()) {
            return {};
        }

        std::unordered_multimap<std::string, std::vector<std::string>> name2EmailsMap;

        for (const auto& account : accounts) {
            if (account.size() < 2) {
                continue;
            }

            const auto& name = account.front();
            std::vector<std::string> emails(account.begin() + 1, account.end());
            std::sort(emails.begin(), emails.end());
            emails.erase(std::unique(emails.begin(), emails.end()), emails.end());

            if (name2EmailsMap.count(name)) {
                auto [first, last] = name2EmailsMap.equal_range(name);
                for (auto it = first; it != last;) {
                    auto item = *it;
                    auto prevEmails = item.second;
                    std::vector<std::string> intersection;
                    std::set_intersection(prevEmails.begin(), prevEmails.end(), 
                                          emails.begin(), emails.end(), 
                                          std::back_inserter(intersection));

                    if (!intersection.empty()) {
                        std::vector<std::string> unionEmails;
                        std::set_union(prevEmails.begin(), prevEmails.end(), 
                                       emails.begin(), emails.end(), 
                                       std::back_inserter(unionEmails));

                        std::sort(unionEmails.begin(), unionEmails.end());
                        emails = unionEmails;

                        it = name2EmailsMap.erase(it);
                    } else {
                        ++it;
                    }
                }
                
                name2EmailsMap.insert({name, emails});
            } else {
                name2EmailsMap.insert({name, emails});
            }
        }

        std::vector<std::vector<string>> res;
        for (const auto& item : name2EmailsMap) {
            const auto& name = item.first;
            std::vector<std::string> emails = item.second;

            std::vector<string> record;
            record.push_back(name);
            record.insert(record.end(), emails.begin(), emails.end());

            res.push_back(record);
        }

        return res;
    }
};
```

#### tag - 典型的 Connected Components（连通分量）问题，尤其是如何构建 graph，需要熟悉下图的各种性质

```cpp
class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        // edge case
        if (accounts.empty()) {
            return {};
        }

        std::unordered_map<std::string, std::vector<std::string>> graph; // key: first email, value: other emails that connect with this email
        std::unordered_map<std::string, std::string> email2NameMap;

        for (const auto& account : accounts) {
            if (account.empty()) {
                continue;
            }

            const auto& name = account[0];
            const auto& firstEmail = account[1];

            for (int i = 1; i < account.size(); ++i) {
                const auto& email = account[i];
                graph[email];
                email2NameMap[email] = name;

                if (i > 1) {
                    graph[firstEmail].push_back(email);
                    graph[email].push_back(firstEmail);
                }
            }
        }

        std::vector<std::vector<std::string>> res;
        std::unordered_set<std::string> visited;

        for (const auto& [email, neighbors] : graph) {
            if (visited.count(email)) {
                continue;
            }

            std::vector<std::string> emails;
            std::queue<std::string> q;

            emails.push_back(email);
            q.push(email);
            visited.insert(email);

            while (!q.empty()) {
                auto size = q.size();

                while (size--) {
                    auto current = q.front();
                    q.pop();

                    for (const auto& neighbor : graph[current]) {
                        if (visited.count(neighbor)) {
                            continue;
                        }

                        emails.push_back(neighbor);
                        q.push(neighbor);
                        visited.insert(neighbor);
                    }
                }
            }

            std::sort(emails.begin(), emails.end());

            std::vector<std::string> account;
            account.push_back(email2NameMap[email]);
            account.insert(account.end(), emails.begin(), emails.end());
            res.push_back(account);
        }

        return res;
    }
};
```

#### union find

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        // edge case
        if (accounts.empty()) {
            return {};
        }

        const int n = accounts.size();

        // initailize union find
        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        std::unordered_map<std::string, std::unordered_set<int>> email2Accounts;

        for (int i = 0; i < n; ++i) {
            auto& account = accounts[i];

            for (int j = 1; j < account.size(); ++j) {
                email2Accounts[account[j]].insert(i);
            }
        }

        for (const auto& [email, accounts] : email2Accounts) {
            const auto frontNode = *accounts.begin();
            for (const auto account : accounts) {
                unite(frontNode, account);
            }
        }

        std::vector<std::vector<int>> groups(n);
        for (int i = 0; i < n; ++i) {
            groups[find(i)].push_back(i);
        }

        std::vector<std::vector<std::string>> res;
        for (const auto& group : groups) {
            if (group.empty()) {
                continue;
            }

            std::vector<std::string> account;

            account.push_back(accounts[group[0]].front());

            std::unordered_set<std::string> emails;
            for (const auto i : group) {
                emails.insert(accounts[i].begin() + 1, accounts[i].end());
            }

            account.insert(account.end(), emails.begin(), emails.end());
            std::sort(account.begin() + 1, account.end());

            res.push_back(std::move(account));
        }

        return res;
    }
};
```

### [399. Evaluate Division](https://leetcode.com/problems/evaluate-division/)

#### tag - Amazon 面试的 currency convert 同款题，可以用 backtrack/BFS/DFS 做，但首先是构建 Weighted Graph，然后如果用 BFS 做，需要把需要计算的节点放到 queue 中，以模拟类似 backtrack 的中间结果

```cpp
class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> graph; // key: a, value: {{b, 2}, {c, 3})
        for (int i = 0; i != equations.size(); ++i) {
            const auto& equation = equations[i];
            const auto& value = values[i];

            const auto& firstVariable = equation.front();
            const auto& secondVariable = equation.back();

            graph[firstVariable].push_back({secondVariable, value});
            graph[secondVariable].push_back({firstVariable, 1 / value});
        }

        std::vector<double> res;

        for (const auto& query : queries) {
            const auto& start = query.front();
            const auto& end = query.back();
            std::vector<std::pair<std::string, double>> path;
            std::unordered_set<std::string> visited;
            double result = -1.0;

            if (graph.count(start) && graph.count(end)) {
                backtrack(graph, result, path, visited, start, end);
            }

            res.push_back(result);
        }

        return res;
    }

private:
    void backtrack(std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>& graph, 
                   double& result, 
                   std::vector<std::pair<std::string, double>>& path, 
                   std::unordered_set<std::string>& visited, 
                   std::string start, 
                   const std::string& end) {
        // collect result
        if (start == end) {
            result = 1.0;
            for (const auto& item : path) {
                result *= item.second; 
            }
            return;
        }

        for (const auto& option : graph[start]) {
            const auto& secondVariable = option.first;
            const auto& value = option.second;

            if (visited.count(secondVariable)) {
                continue;
            }

            // make decision
            path.push_back(option);
            visited.insert(secondVariable);

            backtrack(graph, result, path, visited, secondVariable, end);

            // cancel decision
            visited.erase(secondVariable);
            path.pop_back();
        }
    }
};
```

```cpp
class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> graph; // key: a, value: {{b, 2}, {c, 3})
        for (int i = 0; i != equations.size(); ++i) {
            const auto& equation = equations[i];
            const auto& value = values[i];

            const auto& firstVariable = equation.front();
            const auto& secondVariable = equation.back();

            graph[firstVariable].push_back({secondVariable, value});
            graph[secondVariable].push_back({firstVariable, 1 / value});
        }

        std::vector<double> res;

        for (const auto& query : queries) {
            const auto& start = query.front();
            const auto& end = query.back();

            if (!graph.count(start) || !graph.count(end)) {
                res.push_back(-1.0);
                continue;
            }

            if (start == end) {
                res.push_back(1.0);
                continue;
            }

            std::queue<std::pair<std::string, double>> q;
            std::unordered_set<std::string> visited;

            double result = -1.0;
            q.push({start, 1.0});
            visited.insert(start);

            while (!q.empty()) {
                auto current = q.front();
                q.pop();

                if (current.first == end) {
                    result = current.second;
                    break;
                }

                for (const auto& [secondVariable, value] : graph[current.first]) {
                    if (visited.count(secondVariable)) {
                        continue;
                    }

                    q.push({secondVariable, value * current.second});
                    visited.insert(secondVariable);
                }
            }

            res.push_back(result);
        }

        return res;
    }
};
```

```cpp
class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> graph; // key: a, value: {{b, 2}, {c, 3})
        for (int i = 0; i != equations.size(); ++i) {
            const auto& equation = equations[i];
            const auto& value = values[i];

            const auto& firstVariable = equation.front();
            const auto& secondVariable = equation.back();

            graph[firstVariable].push_back({secondVariable, value});
            graph[secondVariable].push_back({firstVariable, 1 / value});
        }

        std::vector<double> res;

        for (const auto& query : queries) {
            const auto& start = query.front();
            const auto& end = query.back();
            double result = -1.0;
            std::unordered_set<std::string> visited;

            if (graph.count(start) && graph.count(end)) {
                dfs(graph, 1.0, result, visited, start, end);
            }

            res.push_back(result);
        }

        return res;
    }

private:
    void dfs(std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>& graph, 
             double product, 
             double& result,
             std::unordered_set<std::string>& visited,
             std::string start, 
             const std::string& end) {
        if (start == end) {
            result = product;
            return;
        }

        visited.insert(start);

        for (const auto& [secondVariable, value] : graph[start]) {
            if (visited.count(secondVariable)) {
                continue;
            }

            dfs(graph, product * value, result, visited, secondVariable, end);
        }
    }
};
```

### [924. Minimize Malware Spread](https://leetcode.com/problems/minimize-malware-spread/)

#### tag - Adjacency Matrix（邻接矩阵）的 Time Complexity 一般是 O(V^2)，Adjacency List（邻接表）的 Time Complexity 一般是 O(V + E)

```cpp
class Solution {
public:
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        // edge case
        if (graph.empty() || graph.size() != graph[0].size() || initial.empty() || initial.size() > graph.size()) {
            return -1;
        }

        const int n = graph.size();

        std::vector<int> component(n, -1);
        std::vector<int> componentSize;
        int componentId = 0;

        for (int i = 0; i < n; ++i) {
            if (component[i] != -1) {
                continue;
            }

            std::queue<int> q;
            int size = 0;

            q.push(i);
            component[i] = componentId;
            ++size;

            while (!q.empty()) {
                auto current = q.front();
                q.pop();

                for (int neighbor = 0; neighbor < n; ++neighbor) {
                    if (component[neighbor] != -1) {
                        continue;
                    }

                    if (graph[current][neighbor] != 1) {
                        continue;
                    }

                    q.push(neighbor);
                    component[neighbor] = componentId;
                    ++size;
                }
            }

            componentSize.push_back(size);
            ++componentId;
        }

        std::vector<int> infectedCount(componentId, 0);

        for (const auto infectedNode : initial) {
            ++infectedCount[component[infectedNode]];
        }

        std::sort(initial.begin(), initial.end());

        int minimizeNode = initial.front();
        int maxComponentSizeOfOnlyOneInfectedNode = -1;

        for (const auto infectedNode : initial) {
            const auto& componentId = component[infectedNode];

            if (infectedCount[componentId] != 1) {
                continue;
            }

            if (maxComponentSizeOfOnlyOneInfectedNode < componentSize[componentId]) {
                maxComponentSizeOfOnlyOneInfectedNode = componentSize[componentId];
                minimizeNode = infectedNode;
            }
        }

        return minimizeNode;
    }
};

/*
Time Complexity: O(V^2)
Space Complexity: O(V)
*/
```

### [323. Number of Connected Components in an Undirected Graph](https://leetcode.com/problems/number-of-connected-components-in-an-undirected-graph/)

#### tag - 注意必须写 parent[rootB] = rootA; 让整根树都接过去，而不是 parent[b] = rootA; 只过去一个节点

```cpp
class Solution {
private:
    std::vector<int> parent;

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

public:
    int countComponents(int n, vector<vector<int>>& edges) {
        // edge case
        if (n <= 0) {
            return -1;
        }

        int count = n;
        parent.resize(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (const auto& edge : edges) {
            auto a = edge.front();
            auto b = edge.back();
            auto rootA = find(a);
            auto rootB = find(b);

            if (rootA == rootB) {
                continue;
            }

            parent[rootB] = rootA; // note: there is parent[rootB] instead of parent[b]
            --count;
        }

        return count;
    }
};
```

### [130. Surrounded Regions](https://leetcode.com/problems/surrounded-regions/)

#### tag - BFS 时间复杂度分析总结

BFS 的时间复杂度，本质上取决于图的存储方式、节点数量，以及每个节点需要检查多少个邻居。

最常见的三种情况：

| 场景         | 时间复杂度        | 原因                                   |
| ---------- | ------------ | ------------------------------------ |
| 一般图（邻接表 adjacency list）   | \\(O(V+E)\\) | 每个顶点访问一次，每条边检查一次（无向边两次）              |
| 一般图（邻接矩阵 adjacency matrix）  | \\(O(V^2)\\) | 每访问一个顶点，都需要扫描 \\(V\\) 个可能的邻居         |
| 二维网格（Grid） | \\(O(mn)\\)  | 最多 \\(mn\\) 个格子，每个格子只检查固定的 4 或 8 个方向 |

```cpp
class Solution {
public:
    void solve(vector<vector<char>>& board) {
        // edge case
        if (board.empty() || board[0].empty()) {
            return;
        }

        const int m = board.size();
        const int n = board[0].size();

        std::queue<std::pair<int, int>> q;

        for (int i = 0; i < m; ++i) {
            if (board[i][0] == 'O') {
                board[i][0] = 'V';
                q.push({i, 0});
            }

            if (board[i][n - 1] == 'O') {
                board[i][n - 1] = 'V';
                q.push({i, n - 1});
            }
        }

        for (int j = 0; j < n; ++j) {
            if (board[0][j] == 'O') {
                board[0][j] = 'V';
                q.push({0, j});
            }

            if (board[m - 1][j] == 'O') {
                board[m - 1][j] = 'V';
                q.push({m - 1, j});
            }
        }

        static const std::vector<std::pair<int, int>> directions = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1}
        };

        while (!q.empty()) {
            auto [curX, curY] = q.front();
            q.pop();

            for (const auto& [x, y] : directions) {
                std::pair<int, int> next = {curX + x, curY + y};

                if (next.first < 0 || next.first >= m ||
                    next.second < 0 || next.second >= n) {
                    continue;
                }

                if (board[next.first][next.second] == 'X') { // no need to visit
                    continue;
                }

                if (board[next.first][next.second] == 'V') { // visited
                    continue;
                }

                board[next.first][next.second] = 'V';
                q.push(next);
            }
        }

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (board[i][j] == 'V') {
                    board[i][j] = 'O';
                } else {
                    board[i][j] = 'X';
                }
            }
        }
    }
};
```

### [990. Satisfiability of Equality Equations](https://leetcode.com/problems/satisfiability-of-equality-equations/)

#### tag - 先用 == 建立连通关系，再用 != 检查是否存在冲突。别忘了 parent 的初始化

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    bool equationsPossible(vector<string>& equations) {
        // edge case
        if (equations.empty()) {
            return true;
        }

        // initialize union find
        parent.resize(26);
        size.resize(26, 1);
        for (int i = 0; i < 26; ++i) {
            parent[i] = i;
        }

        for (const auto& equation : equations) {
            if (equation[1] == '!') {
                continue;
            }

            int a = equation[0] - 'a';
            int b = equation[3] - 'a';

            unite(a, b);
        }

        for (const auto& equation : equations) {
            if (equation[1] == '=') {
                continue;
            }

            int a = equation[0] - 'a';
            int b = equation[3] - 'a';

            if (find(a) == find(b)) {
                return false;
            }
        }

        return true;
    }
};
```

### [547. Number of Provinces](https://leetcode.com/problems/number-of-provinces/)

#### tag - 可以用 path compression + union by size 去优化

#### union find + path compression + union by size

```cpp
class Solution {
private:
    vector<int> parent;
    vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        // edge case
        if (isConnected.empty() || isConnected.size() != isConnected[0].size()) {
            return -1;
        }

        const int n = isConnected.size();
        int count = n;

        // initialize union find
        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (isConnected[i][j] == 1 && unite(i, j)) {
                    --count;
                }
            }
        }

        return count;
    }
};

/*
Time Complexity: O(n * n * alpha(n))
Space Complexity: O(n)
*/
```

#### dfs + adjacency list + 只遍历矩阵上三角

```cpp
class Solution {
private:
    void dfs(std::unordered_map<int, std::vector<int>>& graph,
             std::unordered_set<int>& visited,
             int city) {
        // base case
        if (visited.count(city)) {
            return;
        }

        visited.insert(city);

        for (const auto neighbor : graph[city]) {
            if (visited.count(neighbor)) {
                continue;
            }

            dfs(graph, visited, neighbor);
        }
    }

public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        // edge case
        if (isConnected.empty() || isConnected[0].empty() || isConnected.size() != isConnected[0].size()) {
            return 0;
        }

        const int n = isConnected.size();

        // build a adjacency list
        std::unordered_map<int, std::vector<int>> graph;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (isConnected[i][j] == 0) {
                    continue;
                }

                graph[i].push_back(j);
                graph[j].push_back(i);
            }
        }

        int provinces = 0;
        std::unordered_set<int> visited;

        for (int city = 0; city < n; ++city) {
            if (visited.count(city)) {
                continue;
            }

            ++provinces;
            dfs(graph, visited, city);
        }

        return provinces;
    }
};

/*
Time Complexity: O(n ^ 2 + V + E), where V is n
Space Complexity: O(V + E)
*/
```

#### dfs + adjacency matrix

```cpp
class Solution {
private:
    void dfs(std::vector<std::vector<int>>& isConnected,
             std::vector<int>& visited,
             int city) {
        const int n = isConnected.size();

        // base case
        if (visited[city]) {
            return;
        }

        visited[city] = true;

        for (int neighbor = 0; neighbor < n; ++neighbor) {
            if (isConnected[city][neighbor] == 0) {
                continue;
            }

            if (visited[neighbor]) {
                continue;
            }

            dfs(isConnected, visited, neighbor);
        }
    }

public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        // edge case
        if (isConnected.empty() || isConnected[0].empty() || isConnected.size() != isConnected[0].size()) {
            return 0;
        }

        const int n = isConnected.size();

        int provinces = 0;
        std::vector<int> visited(n, false);

        for (int city = 0; city < n; ++city) {
            if (visited[city]) {
                continue;
            }

            ++provinces;
            dfs(isConnected, visited, city);
        }

        return provinces;
    }
};

/*
Time Complexity: O(n ^ 2)
Space Complexity: O(n)
*/
```

### [1361. Validate Binary Tree Nodes](https://leetcode.com/problems/validate-binary-tree-nodes/)

#### tag - DFS 不一定需要显式的 Base Case，只要递归能够自然终止即可

```cpp
class Solution {
public:
    bool validateBinaryTreeNodes(int n, vector<int>& leftChild, vector<int>& rightChild) {
        // edge case
        if (n <= 0 || n != leftChild.size() || n != rightChild.size()) {
            return false;
        }

        std::vector<int> indegree(n, 0);
        for (const auto node : leftChild) {
            if (node == -1) {
                continue;
            }
            ++indegree[node];
        }
        for (const auto node : rightChild) {
            if (node == -1) {
                continue;
            }
            ++indegree[node];
        }

        int root = -1;
        int rootNum = 0;
        for (int i = 0; i < n; ++i) {
            if (indegree[i] > 1) {
                return false;
            } else if (indegree[i] == 0) {
                root = i;
                ++rootNum;
            }
        }

        if (rootNum != 1) {
            return false;
        }

        int count = 0;

        dfs(root, count, leftChild, rightChild);

        return count == n;
    }

private:
    void dfs(int node, int& count, const vector<int>& leftChild, const vector<int>& rightChild) {
        ++count;
        
        if (leftChild[node] != -1) {
            dfs(leftChild[node], count, leftChild, rightChild);
        }

        if (rightChild[node] != -1) {
            dfs(rightChild[node], count, leftChild, rightChild);
        }
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(n)
*/
```

```cpp
class Solution {
public:
    bool validateBinaryTreeNodes(int n, vector<int>& leftChild, vector<int>& rightChild) {
        // edge case
        if (n <= 0 || n != leftChild.size() || n != rightChild.size()) {
            return false;
        }

        std::vector<int> indegree(n, 0);
        for (const auto node : leftChild) {
            if (node == -1) {
                continue;
            }
            ++indegree[node];
        }
        for (const auto node : rightChild) {
            if (node == -1) {
                continue;
            }
            ++indegree[node];
        }

        int root = -1;
        int rootNum = 0;
        for (int i = 0; i < n; ++i) {
            if (indegree[i] > 1) {
                return false;
            } else if (indegree[i] == 0) {
                root = i;
                ++rootNum;
            }
        }

        if (rootNum != 1) {
            return false;
        }

        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (int i = 0; i < n; ++i) {
            if (leftChild[i] != -1) {
                unionNodes(i, leftChild[i]);
            }

            if (rightChild[i] != -1) {
                unionNodes(i, rightChild[i]);
            }
        }

        return size[find(root)] == n;
    }

private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }
    
    void unionNodes(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }
    }
};

/*
Time Complexity: O(n * alpha(n))
Space Complexity: O(n)
*/
```

### [261. Graph Valid Tree](https://leetcode.com/problems/graph-valid-tree/)

#### tag - 太小众了，树（Tree）是图（Graph）的一种特殊形式。所有树都是图，但不是所有图都是树。从图论角度来说：Tree = Connected + Acyclic Undirected Graph，也就是：树 = 连通且无环的无向图。Graph Valid Tree 不要求存在指定的 Root，也不限制一个节点连接多少个其他节点。Graph Valid Tree 的关键数学性质：对于有 \(n\) 个节点、\(m\) 条边的无向图，如果 \(m < n-1\)，一定无法连接所有节点。如果 \(m > n-1\)，一定存在环。如果 \(m = n-1\)，只要图连通，就一定没有环。而对于无向图，DFS 过程中：如果访问到一个已经 visited 的节点，并且它不是当前节点的父节点，那么存在环。

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false; // cycle detected
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    bool validTree(int n, vector<vector<int>>& edges) {
        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (const auto& edge : edges) {
            if (!unite(edge[0], edge[1])) {
                return false;
            }
        }

        return size[find(0)] == n;
    }
};

/*
Time Complexity: O(n + m * alpha(n)), where m = edges.size()
Space Complexity: O(n)
*/
```

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    void unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }
    }

public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if (edges.size() != n - 1) {
            return false;
        }

        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (const auto& edge : edges) {
            unite(edge[0], edge[1]);
        }

        return size[find(0)] == n;
    }
};

/*
Time Complexity: O(n + m * alpha(n)) = O(n + (n - 1) * alpha(n)) = O(n * alpha(n)), where m = edges.size()
Space Complexity: O(n)
*/
```

```cpp
class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if (edges.size() != n - 1) {
            return false;
        }

        // build adjacency list
        std::vector<std::vector<int>> graph(n);
        for (const auto& edge : edges) {
            auto a = edge[0];
            auto b = edge[1];

            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        std::vector<bool> visited(n, false);
        if (!dfs(graph, visited, -1, 0)) {
            return false;
        }

        for (const auto v : visited) {
            if (!v) {
                return false;
            }
        }

        return true;
    }

private:
    bool dfs(const std::vector<std::vector<int>>& graph, std::vector<bool>& visited, int parent, int node) {
        visited[node] = true;

        for (const auto neighbor : graph[node]) {
            if (neighbor == parent) {
                continue;
            }

            if (visited[neighbor]) {
                return false;
            }

            if (!dfs(graph, visited, node, neighbor)) {
                return false;
            }
        }

        return true;
    }
};

/*
Time Complexity: O(V + E)
Space Complexity: O(V + E)
*/
```

### [947. Most Stones Removed with Same Row or Column](https://leetcode.com/problems/most-stones-removed-with-same-row-or-column/)

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    void unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }
    }

public:
    int removeStones(vector<vector<int>>& stones) {
        const int n = stones.size();

        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        std::unordered_map<int, std::vector<int>> bucketX;
        std::unordered_map<int, std::vector<int>> bucketY;
        for (int i = 0; i < n; ++i) {
            auto& stone = stones[i];
            int x = stone[0];
            int y = stone[1];

            bucketX[x].push_back(i);
            bucketY[y].push_back(i);
        }

        for (int i = 0; i < n; ++i) {
            auto& stone = stones[i];
            int x = stone[0];
            int y = stone[1];

            for (const auto neighbor : bucketX[x]) {
                if (neighbor == i) {
                    continue;
                }

                unite(neighbor, i);
                break;
            }

            for (const auto neighbor : bucketY[y]) {
                if (neighbor == i) {
                    continue;
                }

                unite(neighbor, i);
                break;
            }
        }

        int res = 0;

        for (int i = 0; i < n; ++i) {
            if (find(i) == i) {
                res += size[i] - 1;
            }
        }

        return res;
    }
};

/*
Time Complexity: O(n * alpha(n))
Space Complexity: O(n)
*/
```

### [967. Numbers With Same Consecutive Differences](https://leetcode.com/problems/numbers-with-same-consecutive-differences/)

#### tag - 如何处理数字进位要好好熟悉下

```cpp
class Solution {
public:
    vector<int> numsSameConsecDiff(int n, int k) {
        std::vector<int> res;

        backtrack(res, n, k, 0, 0);
        
        return res;
    }

private:
    void backtrack(std::vector<int>& res, int n, int k, int digit, int num) {
        // collect results
        if (digit == n) {
            res.push_back(num);
            return;
        }

        for (int i = 0; i < 10; ++i) {
            if (digit == 0 && i == 0) {
                continue;
            }

            if (digit > 0 && std::abs((num % 10) - i) != k) {
                continue;
            }

            // make decision
            num = 10 * num + i;

            backtrack(res, n, k, digit + 1, num);

            // cancel decision
            num = num / 10;
        }
    }
};

/*
Time Complexity: O(2 ^ n)
Space Complexity: O(n * K), where K is the res.size()
*/
```

### [131. Palindrome Partitioning](https://leetcode.com/problems/palindrome-partitioning/)

#### tag - 回溯的时间复杂度分析可以从递归树上的节点数入手，然后节点数 * 每个节点的操作的时间复杂度，总时间复杂度 = 整棵递归树中所有节点执行的本地操作的时间之和。这里有一个关键点：一个节点对应一次 backtrack() 调用，而不是 for 循环的一次迭代。；这道题注意 s.substr(startIndex, i - startIndex + 1)

```cpp
class Solution {
public:
    vector<vector<string>> partition(string s) {
        // edge case
        if (s.empty()) {
            return {};
        }

        std::vector<std::vector<std::string>> res;
        std::vector<std::string> path;

        backtrack(s, res, path, 0);

        return res;
    }

private:
    void backtrack(const std::string& s, 
                   std::vector<std::vector<std::string>>& res, 
                   std::vector<std::string>& path, 
                   int startIndex) {
        // collect results
        if (startIndex == s.size()) {
            res.push_back(path);
            return;
        }

        for (int i = startIndex; i < s.size(); ++i) {
            auto subStr = s.substr(startIndex, i - startIndex + 1);
            if (!isPalindrome(subStr)) {
                continue;
            }

            // make decision
            path.push_back(subStr);

            backtrack(s, res, path, i + 1);

            // cancel decision
            path.pop_back();
        }
    }

    bool isPalindrome(const std::string& s) {
        if (s.size() <= 1) {
            return true;
        }

        for (int left = 0, right = s.size() - 1; left < right; ++left, --right) {
            if (s[left] != s[right]) {
                return false;
            }
        }

        return true;
    }
};

/*
Time Complexity: O(n^2 * 2^n)
Space Complexity: O(n * 2^n), since in the worst case, res has 2^(n - 1) combination
*/
```

### [79. Word Search](https://leetcode.com/problems/word-search/)

#### tag - 一维转二维，除以列数得行，模列数得列。int x = i / n; int y = i % n; backtrack 是可以放在 for 循环里的；提前退出

```cpp
class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        // edge case
        if (word.empty() || board.empty() || board[0].empty()) {
            return false;
        }

        const int m = board.size();
        const int n = board[0].size();

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (board[i][j] != word[0]) {
                    continue;
                }

                bool isFound = false;
                backtrack(board, word, i, j, 0, isFound);
                if (isFound) {
                    return true;
                }
            }
        }

        return false;
    }

private:
    void backtrack(std::vector<std::vector<char>>& board, 
                   const std::string& word, 
                   int x,
                   int y,
                   int startIndex,
                   bool& isFound) {
        // collect results
        if (startIndex == word.size() - 1) {
            isFound = true;
            return;
        }

        const int m = board.size();
        const int n = board[0].size();

        static const std::vector<std::pair<int, int>> directions = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1}
        };

        for (const auto& [dx, dy] : directions) {
            auto nextX = x + dx;
            auto nextY = y + dy;

            if (nextX < 0 || nextX >= m ||
                nextY < 0 || nextY >= n) {
                continue;
            }

            if (board[nextX][nextY] != word[startIndex + 1]) {
                continue;
            }

            auto original = board[x][y];
            // make decision
            board[x][y] = '#';

            backtrack(board, word, nextX, nextY, startIndex + 1, isFound);

            // cancel decision
            board[x][y] = original;

            if (isFound) {
                break;
            }
        }
    }
};

/*
Time Complexity: O(m * n * 3^k), where k is word.size()
Space Complexity: O(k)
*/
```

### [17. Letter Combinations of a Phone Number](https://leetcode.com/problems/letter-combinations-of-a-phone-number/)

```cpp
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        // edge case
        if (digits.empty()) {
            return {};
        }

        std::vector<std::string> res;
        std::string path;

        backtrack(res, path, digits, 0);

        return res;
    }

private:
    void backtrack(std::vector<std::string>& res, 
                   std::string& path,
                   const std::string& digits,
                   int startIndex) {
        // collect results
        if (path.size() == digits.size()) {
            res.push_back(path);
            return;
        }
        
        static const std::unordered_map<char, std::vector<char>> digit2Chars = {
            {'2', {'a', 'b', 'c'}},
            {'3', {'d', 'e', 'f'}},
            {'4', {'g', 'h', 'i'}},
            {'5', {'j', 'k', 'l'}},
            {'6', {'m', 'n', 'o'}},
            {'7', {'p', 'q', 'r', 's'}},
            {'8', {'t', 'u', 'v'}},
            {'9', {'w', 'x', 'y', 'z'}},
        };

        for (const auto ch : digit2Chars.at(digits[startIndex])) {
            // make decision
            path.push_back(ch);

            backtrack(res, path, digits, startIndex + 1);

            // cancel decision
            path.pop_back();
        }
    }
};

/*
Time Complexity: O(n * 4^n), where n is from res.push_back(path);, 4^n is the worst case of choosing 7 or 9 always
Space Complexity: O(n * 4^n)
*/
```

### [93. Restore IP Addresses](https://leetcode.com/problems/restore-ip-addresses/)

#### tag - 值得复习

```cpp
class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        // edge case
        if (s.size() < 4 || s.size() > 12) {
            return {};
        }

        std::vector<std::string> res;
        std::string path;

        backtrack(s, res, path, 0, 4);

        return res;
    }

private:
    void backtrack(const std::string& s,
                   std::vector<std::string>& res,
                   std::string& path,
                   int startIndex,
                   int secNum) {
        // collect results
        if (secNum == 0) {
            if (startIndex == s.size()) {
                res.push_back(path);
            }
            
            return;
        }

        for (int i = startIndex; i < s.size() && i < startIndex + 3; ++i) {
            auto num = s.substr(startIndex, i - startIndex + 1);
            if (!isValid(num)) {
                continue;
            }

            // make decision
            int originalSize = path.size();
            if (!path.empty()) {
                path.append(".");
            }
            path.append(num);
            --secNum;

            backtrack(s, res, path, i + 1, secNum);

            // cancel decision
            ++secNum;
            path.resize(originalSize);
        }
    }

    bool isValid(const std::string& num) {
        if (num.size() < 1 || num.size() > 3) {
            return false;
        }

        if (num[0] == '0' && num.size() > 1) {
            return false;
        }

        int number = std::stoi(num);

        if (number < 0 || number > 255) {
            return false;
        }

        return true;
    }
};

/*
Time Complexity: O(3 * n * 3^3), where n is s.size()
Space Complexity: O(n * 3^3)
*/
```

### [784. Letter Case Permutation](https://leetcode.com/problems/letter-case-permutation/)

```cpp
class Solution {
public:
    vector<string> letterCasePermutation(string s) {
        // edge case
        if (s.empty()) {
            return {};
        }

        std::vector<std::string> res;
        std::string path;

        backtrack(s, res, path, 0);

        return res;
    }

private:
    void backtrack(const string& s, 
                   std::vector<std::string>& res, 
                   std::string& path,
                   int startIndex) {
        // collect results
        if (startIndex == s.size()) {
            res.push_back(path);
            return;
        }

        char curCh = s[startIndex];
        if (std::isdigit(curCh)) {
            // make decision
            path.push_back(curCh);

            backtrack(s, res, path, startIndex + 1);

            // cancel decision
            path.pop_back();
        } else if (std::isalpha(curCh)) {
            // make decision
            path.push_back(std::toupper(curCh));

            backtrack(s, res, path, startIndex + 1);

            // cancel decision
            path.pop_back();

            // make decision
            path.push_back(std::tolower(curCh));

            backtrack(s, res, path, startIndex + 1);

            // cancel decision
            path.pop_back();
        }
    }
};

/*
Time Complexity: O(n * 2^k), where n is s.size(), k is the total numbers of letters in s
Space Complexity: O(n * 2^k)
*/
```

### [1219. Path with Maximum Gold](https://leetcode.com/problems/path-with-maximum-gold/)

#### tag - // collect results 的位置可以灵活调整，也不用一定要写 return，path 全走完自然会 return；潜在 Bug：static const int m / n。因为 static 局部变量只初始化一次。如果后续使用不同尺寸的 grid 再次调用函数，m 和 n 不会更新，可能导致越界。

```cpp
class Solution {
public:
    int getMaximumGold(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }

        int res = 0;
        int path = 0;

        const int m = grid.size();
        const int n = grid[0].size();

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) {
                    continue;
                }

                backtrack(grid, i, j, res, path);
            }
        }

        return res;
    }

private:
    void backtrack(std::vector<std::vector<int>>& grid,
                   int x, 
                   int y,
                   int& res,
                   int path) {
        const int m = grid.size();
        const int n = grid[0].size();

        static const std::vector<std::pair<int, int>> directions = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1}
        };

        // make decision
        path += grid[x][y];
        auto originalValue = grid[x][y];
        grid[x][y] = 0;

        // collect results
        res = std::max(res, path);

        for (const auto& [dx, dy] : directions) {
            auto nextX = x + dx;
            auto nextY = y + dy;

            if (nextX < 0 || nextX >= m ||
                nextY < 0 || nextY >= n) {
                continue;
            }

            if (grid[nextX][nextY] == 0) {
                continue;
            }

            backtrack(grid, nextX, nextY, res, path);
        }

        // cancel decision
        grid[x][y] = originalValue;
        path -= grid[x][y];
    }
};

/*
Time Complexity: O(m * n * 3^(m * n))
Time Complexity: O(m * n), considered stack depth
*/
```

### [638. Shopping Offers](https://leetcode.com/problems/shopping-offers/)

```cpp
class Solution {
public:
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        // edge case
        if (price.empty() || price.size() != needs.size()) {
            return -1;
        }

        const int n = needs.size();

        for (int i = 0; i < n; ++i) {
            std::vector<int> oneItemSpecial(n + 1, 0);

            oneItemSpecial[i] = 1;
            oneItemSpecial[n] = price[i];

            special.push_back(oneItemSpecial);
        }

        int res = INT_MAX;
        std::map<vector<int>, int> memo;

        backtrack(special, needs, memo, res, 0);

        return res;
    }

private:
    void backtrack(const vector<vector<int>>& special, 
                   const vector<int>& needs,
                   std::map<vector<int>, int>& memo,
                   int& res,
                   int totalPrice) {
        if (totalPrice >= res) {
            return;
        }

        if (memo.count(needs) && memo[needs] <= totalPrice) {
            return;
        }

        memo[needs] = totalPrice;

        // collect results
        if (isNeedsEmpty(needs)) {
            res = std::min(res, totalPrice);
            return;
        }

        const int n = needs.size();

        for (const auto& oneSpecial : special) {
            auto price = oneSpecial.back();

            // make decision
            auto newNeeds = needs;
            bool meetReq = true;
            for (int i = 0; i < n; ++i) {
                newNeeds[i] = needs[i] - oneSpecial[i];
                if (newNeeds[i] < 0) {
                    meetReq = false;
                    break;
                }
            }
            if (!meetReq) {
                continue;
            }

            totalPrice += price;

            backtrack(special, newNeeds, memo, res, totalPrice);

            // cancel decision
            totalPrice -= price;
        }
    }

    bool isNeedsEmpty(const vector<int>& needs) {
        for (const auto node : needs) {
            if (node != 0) {
                return false;
            }
        }

        return true;
    }
};
```

### [110. Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)

#### tag - 这道题需要用 Bottom-up DFS。Top-down/Bottom-up 是递归设计思路，Preorder/Postorder 是遍历顺序。 它们通常对应，但不完全等价。另外，即使是 Bottom-up DFS，程序也必须先从根节点进入递归，再逐层下降。所谓 Bottom-up，指的是子树结果先计算完成，再向上传递和组合。面试中的判断技巧：如果当前节点需要向子节点传递信息，例如当前路径和、路径上的最大值，通常考虑 Top-down DFS。如果当前节点需要等待子节点返回结果，例如子树高度、直径、最大路径和，通常考虑 Bottom-up DFS。

#### Top-down DFS

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    bool isBalanced(TreeNode* root) {
        // base case
        if (!root) {
            return true;
        }

        if (std::abs(depth(root->left) - depth(root->right)) > 1) {
            return false;
        }

        return isBalanced(root->left) && isBalanced(root->right);
    }

    int depth(TreeNode* root) {
        // base case
        if (!root) {
            return 0;
        }

        return std::max(depth(root->left), depth(root->right)) + 1;
    }
};

/*
Time Complexity: O(n^2), where n is the size of nodes
Space Complexity: O(h), where h is the height of the tree, in the worst case, h = n
*/
```

#### Bottom-up DFS

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    bool isBalanced(TreeNode* root) {
        return depth(root) != -1;
    }

    int depth(TreeNode* root) {
        // base case
        if (!root) {
            return 0;
        }

        int left = depth(root->left);
        if (left == -1) {
            return -1;
        }

        int right = depth(root->right);
        if (right == -1) {
            return -1;
        }

        if (std::abs(left - right) > 1) {
            return -1;
        }

        return std::max(left, right) + 1;
    }
};

/*
Time Complexity: O(n), where n is the size of nodes
Space Complexity: O(h), where h is the height of the tree, in the worst case, h = n
*/
```

### [38. Count and Say](https://leetcode.com/problems/count-and-say/)

#### recursive

```cpp
class Solution {
public:
    string countAndSay(int n) {
        // edge case
        if (n < 1 || n > 30) {
            return "";
        }

        // base case
        if (n == 1) {
            return "1";
        }

        std::string str = countAndSay(n - 1);

        return say(str);
    }

private:
    std::string say(const std::string& str) {
        std::string rle;

        for (int left = 0; left < str.size(); ) {
            int right = left;
            while (right < str.size() && str[right] == str[left]) {
                ++right;
            }

            rle += std::to_string(right - left);
            rle += str[left];
            
            left = right;
        }

        return rle;
    }
};
```

#### iterative

```cpp
class Solution {
public:
    string countAndSay(int n) {
        // edge case
        if (n < 1 || n > 30) {
            return "";
        }

        std::string rle = "1";

        for (int i = 1; i < n; ++i) {
            std::string next;

            for (int left = 0; left < rle.size(); ) {
                int right = left;
                while (right < rle.size() && rle[right] == rle[left]) {
                    ++right;
                }

                next += std::to_string(right - left);
                next += rle[left];
                
                left = right;
            }

            rle = next;
        }

        return rle;
    }
};

/*
Time Complexity: O(n * l), where l is the average size of rle
Space Complexity: O(k), where k is rle.size()
*/
```

### [373. Find K Pairs with Smallest Sums](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/)

#### tag - 好题，可以帮助理解 Min Heap/priority_queue + K-way Merge

```cpp
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        // edge case
        if (nums1.empty() || nums2.empty() || k <= 0) {
            return {};
        }

        using T = std::tuple<long long, int, int>;

        auto cmp = [](const T& a, const T& b) {
            return std::get<0>(a) > std::get<0>(b);
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        auto num2 = nums2[0];
        for (int i = 0; i < std::min(k, (int)nums1.size()); ++i) {
            auto num1 = nums1[i];
            pq.push({(long long)num1 + num2, i, 0});
        }

        std::vector<std::vector<int>> res;

        while (k-- && !pq.empty()) {
            auto [total, i, j] = pq.top();
            pq.pop();

            res.push_back({nums1[i], nums2[j]});

            if (j + 1 < nums2.size()) {
                pq.push({(long long)nums1[i] + nums2[j + 1], i, j + 1});
            }
        }

        return res;
    }
};

/*
[1, 2] -> [1, 4] -> [1, 6]
[7, 2] -> [7, 4] -> [7, 6]
[11, 2] -> [11, 4] -> [11, 6]

n = nums1.size()
m = nums2.size()
h = min(n,k)
Time Complexity: O(k * log(h))
Space Complexity: O(h)
*/
```

### [378. Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)

#### K-way Merge

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        // edge case
        if (matrix.empty() || matrix[0].empty()) {
            return INT_MAX;
        }

        const int m = matrix.size();
        const int n = matrix[0].size();

        if (k <= 0 || k > m * n) {
            return INT_MAX;
        }

        using T = std::tuple<int, int, int>;
        auto cmp = [](const T& a, const T& b) {
            return std::get<0>(a) > std::get<0>(b);
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        for (int i = 0; i < std::min(m, k); ++i) {
            pq.push({matrix[i][0], i, 0});
        }

        int res = 0;

        while (k--) {
            auto [num, i, j] = pq.top();
            pq.pop();

            res = num;

            if (j + 1 < n) {
                pq.push({matrix[i][j + 1], i, j + 1});
            }
        }

        return res;
    }
};

/*
1,  3,  5
6,  7,  12
11, 14, 14

Time Complexity: O(k * log(std::min(m, k))), since in every iteration, pq will pop 1 element and push 1 elements
Space Complexity: O(std::min(m, k))
*/
```

#### 用 visited，代码更直观，如果直接用 matrix，visit 后把 matrix[i][j] 赋值为 INT_MAX，也可以，但代码不是很直观

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        // edge case
        if (matrix.empty() || matrix[0].empty()) {
            return INT_MAX;
        }

        const int m = matrix.size();
        const int n = matrix[0].size();

        if (k <= 0 || k > m * n) {
            return INT_MAX;
        }

        using T = std::tuple<int, int, int>;
        auto cmp = [](const T& a, const T& b) {
            return std::get<0>(a) > std::get<0>(b);
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;
        std::vector<std::vector<bool>> visited(m, std::vector<bool>(n, false));

        pq.push({matrix[0][0], 0, 0});
        visited[0][0] = true;

        int res = 0;

        while (k--) {
            auto [num, i, j] = pq.top();
            pq.pop();

            res = num;

            if (i + 1 < m && !visited[i + 1][j]) {
                pq.push({matrix[i + 1][j], i + 1, j});
                visited[i + 1][j] = true;
            }

            if (j + 1 < n && !visited[i][j + 1]) {
                pq.push({matrix[i][j + 1], i, j + 1});
                visited[i][j + 1] = true;
            }
        }

        return res;
    }
};

/*
1,  3,  5
6,  7,  12
11, 14, 14

Time Complexity: O(m * n + k * log(k)), since in every iteration, pq will pop 1 element and push 2 elements
Space Complexity: O(m * n)
*/
```

#### 不用 visited

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        // edge case
        if (matrix.empty() || matrix[0].empty()) {
            return INT_MAX;
        }

        const int m = matrix.size();
        const int n = matrix[0].size();

        if (k <= 0 || k > m * n) {
            return INT_MAX;
        }

        using T = std::tuple<int, int, int>;
        auto cmp = [](const T& a, const T& b) {
            return std::get<0>(a) > std::get<0>(b);
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        pq.push({matrix[0][0], 0, 0});
        matrix[0][0] = INT_MAX;

        int res = 0;

        while (k--) {
            auto [num, i, j] = pq.top();
            pq.pop();

            res = num;

            if (i + 1 < m && matrix[i + 1][j] != INT_MAX) {
                pq.push({matrix[i + 1][j], i + 1, j});
                matrix[i + 1][j] = INT_MAX;
            }

            if (j + 1 < n && matrix[i][j + 1] != INT_MAX) {
                pq.push({matrix[i][j + 1], i, j + 1});
                matrix[i][j + 1] = INT_MAX;
            }
        }

        return res;
    }
};

/*
1,  3,  5
6,  7,  12
11, 14, 14

Time Complexity: O(k * log(k)), since in every iteration, pq will pop 1 element and push 2 elements
Space Complexity: O(k)
*/
```

### [355. Design Twitter](https://leetcode.com/problems/design-twitter/)

#### tag - 典型的 oop 题目，面试 amazon 这类公司前可以复习下

```cpp
class Twitter {
private:
    struct Tweet {
        int tweetId;
        long long timestamp;
    };
    
    struct Node {
        long long timestamp;
        int userId;
        int index;
    };

    long long timer = 0;

    std::unordered_map<int, std::vector<Tweet>> tweets; // key: userId, value: tweets
    std::unordered_map<int, std::unordered_set<int>> following; // key: userId, value: followeeIds

public:
    Twitter() {}
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({tweetId, timer++});
    }
    
    vector<int> getNewsFeed(int userId) {
        std::vector<int> res;

        auto cmp = [](const Node& a, const Node& b) {
            return a.timestamp < b.timestamp;
        };
        std::priority_queue<Node, std::vector<Node>, decltype(cmp)> pq;

        auto pushLatest = [&](const int uid) {
            if (tweets[uid].empty()) {
                return;
            }

            pq.push({tweets[uid].back().timestamp, uid, (int)tweets[uid].size() - 1});
        };

        pushLatest(userId);

        for (const auto followeeId : following[userId]) {
            pushLatest(followeeId);
        }

        int k = 10;

        while (k-- && !pq.empty()) {
            auto [ts, uid, idx] = pq.top();
            pq.pop();

            res.push_back(tweets[uid][idx].tweetId);

            if (idx > 0) {
                pq.push({tweets[uid][idx - 1].timestamp, uid, idx - 1});
            }
        }

        return res;
    }
    
    void follow(int followerId, int followeeId) {
        if (followerId == followeeId) {
            return;
        }

        following[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        if (followerId == followeeId) {
            return;
        }

        following[followerId].erase(followeeId);
    }
};

/**
 * Your Twitter object will be instantiated and called as such:
 * Twitter* obj = new Twitter();
 * obj->postTweet(userId,tweetId);
 * vector<int> param_2 = obj->getNewsFeed(userId);
 * obj->follow(followerId,followeeId);
 * obj->unfollow(followerId,followeeId);
 */

 /*
 k = 10
 m = average size of user + folloees
 n = std::min(k, m)
 Time Complexity: O(m + n * log(m))
 Space Complexity: O(m)
 */
```

### [215. Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)

#### tag - 重点掌握 min heap，quick select 也可进阶掌握

#### max heap

```cpp
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0 || k > nums.size()) {
            return INT_MIN;
        }

        std::priority_queue<int, std::vector<int>, std::less<int>> pq;

        for (const auto num : nums) {
            pq.push(num);
        }

        int res = 0;

        while (k--) {
            res = pq.top();
            pq.pop();
        }

        return res;
    }
};

/*
Time Complexity: O(n * log(n)), where n is nums.size()
Space Complexity: O(n)
*/
```

#### min heap

```cpp
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0 || k > nums.size()) {
            return INT_MIN;
        }

        std::priority_queue<int, std::vector<int>, std::greater<int>> pq;

        for (const auto num : nums) {
            pq.push(num);

            if (pq.size() > k) {
                pq.pop();
            }
        }

        return pq.top();
    }
};

/*
Time Complexity: O(n * log(k)), where n is nums.size(), there are at most k elements in the pq
Space Complexity: O(k)
*/
```

#### quick select

```cpp
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0 || k > nums.size()) {
            return INT_MIN;
        }

        const int n = nums.size();

        int left = 0;
        int right = n - 1;
        const int target = k - 1; // since nums is 0-indexed

        while (left <= right) {
            int pivotIndex = partition(nums, left, right);

            if (pivotIndex == target) {
                return nums[pivotIndex];
            } else if (pivotIndex > target) {
                right = pivotIndex - 1;
            } else /*if (pivotIndex < target)*/ {
                left = pivotIndex + 1;
            }
        }

        return -1;
    }

private:
    int partition(vector<int>& nums, int left, int right) {
        int randIndex = left + rand() % (right - left + 1);
        std::swap(nums[randIndex], nums[right]);
        
        int pivot = nums[right];
        int i = left;

        for (int j = left; j < right; ++j) {
            if (nums[j] > pivot) {
                std::swap(nums[i], nums[j]);
                ++i;
            }
        }

        std::swap(nums[i], nums[right]);

        return i;
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(1)
*/
```

### [451. Sort Characters By Frequency](https://leetcode.com/problems/sort-characters-by-frequency/)

#### tag - bucket sort 解法挺有趣，推荐掌握

#### max heap

```cpp
class Solution {
public:
    string frequencySort(string s) {
        // edge case
        if (s.empty()) {
            return s;
        }

        std::unordered_map<char, int> frequency; // key: char, value: frequency

        for (const auto ch : s) {
            ++frequency[ch];
        }

        using T = std::pair<char, int>;

        auto cmp = [](const T& a, const T& b) {
            return a.second < b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        for (const auto item : frequency) {
            pq.push(item);
        }

        std::string res;
        res.reserve(s.size());

        while (!pq.empty()) {
            auto [ch, count] = pq.top();
            pq.pop();

            res.append(count, ch);
        }

        return res;
    }
};

/*
Time Complexity: O(n + k * log(k)), where n is s.size(), k is size of different char
Space Complexity: O(n + k)
*/
```

#### bucket sort

```cpp
class Solution {
public:
    string frequencySort(string s) {
        // edge case
        if (s.empty()) {
            return s;
        }

        std::unordered_map<char, int> frequency; // key: char, value: frequency

        for (const auto ch : s) {
            ++frequency[ch];
        }

        std::vector<std::string> buckets(s.size() + 1); // index: frequency

        for (const auto& [ch, count] : frequency) {
            buckets[count].push_back(ch);
        }

        std::string res;
        res.reserve(s.size());

        for (int i = buckets.size() - 1; i >= 1; --i) {
            if (buckets[i].empty()) {
                continue;
            }

            for (const auto ch : buckets[i]) {
                res.append(i, ch);
            }
        }

        return res;
    }
};

/*
Time Complexity: O(n), where n is s.size()
Space Complexity: O(n)
*/
```

### [703. Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/)

#### tag - 这题由于 nums 是无序的，所以不能用 i < std::min(k, (int)nums.size())

```cpp
class KthLargest {
private:
    int k_;
    // min heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq_;

public:
    KthLargest(int k, vector<int>& nums) {
        // edge case
        if (k <= 0) {
            return;
        }

        k_ = k;

        for (int i = 0; i < nums.size(); ++i) {
            pq_.push(nums[i]);

            if (pq_.size() > k_) {
                pq_.pop();
            }
        }
    }
    
    int add(int val) {
        pq_.push(val);

        if (pq_.size() > k_) {
            pq_.pop();
        }

        return pq_.top();
    }
};

/*
Time Complexity: KthLargest: O(n * log(k)), add: O(log(k))
Space Complexity: O(k)
*/

/**
 * Your KthLargest object will be instantiated and called as such:
 * KthLargest* obj = new KthLargest(k, nums);
 * int param_1 = obj->add(val);
 */
```

### [347. Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)

#### tag - 这题用 min heap 比 max heap 好。另外这题最有复杂度的解法除了用 bucket sort，用 quick select 也可以是时间复杂度到 O(n)，quick select 需要练习下，quick select while (left < right)：当搜索区间只剩一个元素时直接退出循环，因为此时 left == right == target，无需再执行 partition，但需要在循环外处理结果。while (left <= right)：当搜索区间只剩一个元素时仍会执行一次 partition，通过 pivotIndex == target 退出循环，可以在循环内直接返回结果。两种写法都正确，区别在于是否执行最后一次 partition，以及循环结束后如何处理结果。

#### max heap

```cpp
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<int, int> frequency; // key: num, value: frequency

        for (const auto num : nums) {
            ++frequency[num];
        }

        using T = std::pair<int, int>;

        // max heap
        auto cmp = [](const T& a, const T& b) {
            return a.second < b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        for (const auto& item : frequency) {
            pq.push(item);
        }

        std::vector<int> res;
        res.reserve(k);

        while (k-- && !pq.empty()) {
            auto [num, count] = pq.top();
            pq.pop();

            res.push_back(num);
        }

        return res;
    }
};

/*
Time Complexity: O(n + m * log(m) + k * log(m)), where n is nums.size(), m is size of different num
Space Complexity: O(m + k)
*/
```

#### min heap

```cpp
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<int, int> frequency; // key: num, value: frequency

        for (const auto num : nums) {
            ++frequency[num];
        }

        using T = std::pair<int, int>;

        // min heap
        auto cmp = [](const T& a, const T& b) {
            return a.second > b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        for (const auto& item : frequency) {
            pq.push(item);

            if (pq.size() > k) {
                pq.pop();
            }
        }

        std::vector<int> res;
        res.reserve(k);

        while (!pq.empty()) {
            auto [num, count] = pq.top();
            pq.pop();

            res.push_back(num);
        }

        return res;
    }
};

/*
Time Complexity: O(n + m * log(k) + k * log(k)), where n is nums.size(), m is size of different num
Space Complexity: O(m + k)
*/
```

#### bucket sort

```cpp
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<int, int> frequency; // key: num, value: frequency

        for (const auto num : nums) {
            ++frequency[num];
        }

        std::vector<std::vector<int>> buckets(nums.size() + 1); // index: frequency
        for (const auto& [num, count] : frequency) {
            buckets[count].push_back(num);
        }

        std::vector<int> res;
        res.reserve(k);

        for (int i = buckets.size() - 1; i > 0; --i) {
            if (buckets[i].empty()) {
                continue;
            }

            for (const auto num : buckets[i]) {
                res.push_back(num);

                if (res.size() == k) {
                    return res;
                }
            }
        }

        return {};
    }
};

/*
Time Complexity: O(n), where n is nums.size()
Space Complexity: O(n)
*/
```

#### quick select

```cpp
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<int, int> frequency; // key: num, value: frequency

        for (const auto num : nums) {
            ++frequency[num];
        }

        // quick select
        std::vector<std::pair<int, int>> items(frequency.begin(), frequency.end());
        int left = 0;
        int right = items.size() - 1;
        const int target = k - 1;

        while (left <= right) {
            int mid = partition(items, left, right);

            if (mid == target) {
                break;
            } else if (mid > target) {
                right = mid - 1;
            } else /*if (mid < target)*/ {
                left = mid + 1;
            }
        }

        std::vector<int> res;
        res.reserve(k);

        for (int i = 0; i < k; ++i) {
            res.push_back(items[i].first);
        }

        return res;
    }

private:
    int partition(std::vector<std::pair<int, int>>& items, int left, int right) {
        auto pivot = items[right];
        int i = left;

        for (int j = left; j < right; ++j) {
            if (items[j].second > pivot.second) {
                std::swap(items[j], items[i]);
                ++i;
            }
        }

        std::swap(items[i], items[right]);

        return i;
    }
};

/*
Time Complexity: O(n), where n is nums.size(), m is size of different num
Space Complexity: O(m + k)
*/
```

### [692. Top K Frequent Words](https://leetcode.com/problems/top-k-frequent-words/)

#### tag - 跟 347 一模一样

#### max heap

```cpp
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        // edge case
        if (words.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<string, int> frequency; // key: word, value: frequency

        for (const auto& word : words) {
            ++frequency[word];
        }

        using T = std::pair<string, int>;

        // max heap
        auto cmp = [](const T& a, const T& b) {
            if (a.second != b.second) {
                return a.second < b.second;
            }
            return a.first > b.first;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        for (const auto& item : frequency) {
            pq.push(item);
        }

        std::vector<string> res;
        res.reserve(k);

        while (k-- && !pq.empty()) {
            auto [word, count] = pq.top();
            pq.pop();

            res.push_back(word);
        }

        return res;
    }
};

/**
 * Time Complexity: O(n + m * log(m) * L + k * log(m) * L)
 * Space Complexity: O(m + k) (excluding string storage)
 *
 * n: words.size()
 * m: number of distinct words
 * L: maximum word length
 */
```

#### min heap

```cpp
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        // edge case
        if (words.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<string, int> frequency; // key: word, value: frequency

        for (const auto& word : words) {
            ++frequency[word];
        }

        using T = std::pair<string, int>;

        // min heap
        auto cmp = [](const T& a, const T& b) {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first < b.first;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq;

        for (const auto& item : frequency) {
            pq.push(item);

            if (pq.size() > k) {
                pq.pop();
            }
        }

        std::vector<string> res;
        res.reserve(k);

        while (!pq.empty()) {
            auto [word, count] = pq.top();
            pq.pop();

            res.push_back(word);
        }

        std::reverse(res.begin(), res.end());

        return res;
    }
};

/**
 * Time Complexity: O(n + m * log(k) * L + k * log(k) * L)
 * Space Complexity: O(m + k) (excluding string storage)
 *
 * n: words.size()
 * m: number of distinct words
 * L: maximum word length
 */
```

#### bucket sort

```cpp
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        // edge case
        if (words.empty() || k <= 0) {
            return {};
        }

        std::unordered_map<string, int> frequency; // key: word, value: frequency

        for (const auto& word : words) {
            ++frequency[word];
        }

        std::vector<std::vector<string>> buckets(words.size() + 1); // index: frequency

        for (const auto& [word, count] : frequency) {
            buckets[count].push_back(word);
        }

        std::vector<string> res;
        res.reserve(k);

        for (int i = buckets.size() - 1; i > 0; --i) {
            if (buckets[i].empty()) {
                continue;
            }

            std::sort(buckets[i].begin(), buckets[i].end());

            for (const auto& word : buckets[i]) {
                res.push_back(word);

                if (res.size() == k) {
                    return res;
                }
            }
        }

        return {};
    }
};

/**
 * Time Complexity: O(n * L + m * log(m) * L)
 * Space Complexity: O(n + m) (excluding string storage)
 *
 * n: words.size()
 * m: number of distinct words
 * L: maximum word length
 */
```

### [295. Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/)

#### tag - two heaps. step 1: insert into lower, step 2: maintain ordering, step 3: balance heap sizes

#### original version

```cpp
class MedianFinder {
private:
    // max heap
    std::priority_queue<int, std::vector<int>, std::less<int>> lower;
    // min heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> upper;

public:
    MedianFinder() {}
    
    void addNum(int num) {
        // edge case
        if (lower.empty() && upper.empty()) {
            lower.push(num);
            return;
        } else if (lower.empty() && !upper.empty()) {
            if (upper.top() >= num) {
                lower.push(num);
            } else {
                lower.push(upper.top());
                upper.pop();
                upper.push(num);
            }
            return;
        } else if (!lower.empty() && upper.empty()) {
            if (lower.top() <= num) {
                upper.push(num);
            } else {
                upper.push(lower.top());
                lower.pop();
                lower.push(num);
            }
            return;
        }

        // make sure lower.size() == upper.size() or lower.size() == upper.size() + 1
        auto lowerNum = lower.top();
        auto upperNum = upper.top();

        if (lower.size() == upper.size()) {
            if (num >= lowerNum && num <= upperNum) {
                lower.push(num);
            } else if (num < lowerNum) {
                lower.push(num);
            } else if (num > upperNum) {
                lower.push(upper.top());
                upper.pop();
                upper.push(num);
            }
        } else /*if (lower.size() == upper.size() + 1)*/ {
            if (num >= lowerNum && num <= upperNum) {
                upper.push(num);
            } else if (num < lowerNum) {
                upper.push(lower.top());
                lower.pop();
                lower.push(num);
            } else if (num > upperNum) {
                upper.push(num);
            }
        }
    }
    
    double findMedian() {
        // edge case
        if (lower.empty() && upper.empty()) {
            return 0;
        }

        if (lower.size() == upper.size()) {
            return ((double)lower.top() + (double)upper.top()) / 2;
        } else /*if (lower.size() == upper.size() + 1)*/ {
            return lower.top();
        }
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
```

#### better version

```cpp
class MedianFinder {
private:
    // max heap
    std::priority_queue<int, std::vector<int>, std::less<int>> lower;
    // min heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> upper;

public:
    MedianFinder() {}
    
    void addNum(int num) {
        // make sure lower.size() == upper.size() or lower.size() == upper.size() + 1
        // step 1: insert into lower
        lower.push(num);

        // step 2: maintain ordering
        upper.push(lower.top());
        lower.pop();

        // step 3: balance heap sizes
        if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }
    
    double findMedian() {
        // edge case
        if (lower.empty() && upper.empty()) {
            return 0;
        }

        if (lower.size() == upper.size()) {
            return ((double)lower.top() + (double)upper.top()) / 2;
        } else /*if (lower.size() == upper.size() + 1)*/ {
            return lower.top();
        }
    }
};

/*
Time Complexity: addNum: O(log(n)), findMedian: O(1)
Space Complexity: O(n)
*/

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
```

### [870. Advantage Shuffle](https://leetcode.com/problems/advantage-shuffle/)

#### tag - 这个 solution 背也要背下来，核心思路：田忌赛马，贪心策略：能赢就用刚好足够赢的最小数字，赢不了就拿最小数字去牺牲。

```cpp
class Solution {
public:
    vector<int> advantageCount(vector<int>& nums1, vector<int>& nums2) {
        // edge case
        if (nums1.empty() || nums1.size() != nums2.size()) {
            return {};
        }

        const int n = nums1.size();
        
        std::sort(nums1.begin(), nums1.end());

        // sort nums2 while preserving original indices
        std::vector<std::pair<int, int>> sortedNums2;
        sortedNums2.reserve(n);

        for (int i = 0; i < n; ++i) {
            sortedNums2.push_back({nums2[i], i});
        }
        std::sort(sortedNums2.begin(), sortedNums2.end());

        std::vector<int> res(n);

        int left = 0;
        int right = n - 1;

        for (const auto num : nums1) {
            if (num > sortedNums2[left].first) {
                // win against the smallest remaining element
                res[sortedNums2[left].second] = num;
                ++left;
            } else {
                // sacrifice against the largest remaining element
                res[sortedNums2[right].second] = num;
                --right;
            }
        }

        return res;
    }
};

/*
Time Complexity: O(n * log(n) + n)
Space Complexity: O(n)
*/
```

### [75. Sort Colors](https://leetcode.com/problems/sort-colors/)

#### tag - 好题，三指针问题，遇到 0 时，可以执行 mid++，遇到 2 时，不能执行 mid++。核心区别在于：交换 0 时，我们知道换回来的元素是什么；交换 2 时，我们不知道换回来的元素是什么。面试的时候可以直接画图：0 0 0 left 1 1 1 mid unkown right 2 2 2

```cpp
class Solution {
public:
    void sortColors(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return;
        }

        const int n = nums.size();

        int left = 0;
        int mid = 0;
        int right = n - 1;

        while (mid <= right) {
            if (nums[mid] == 0) {
                std::swap(nums[mid++], nums[left++]);
            } else if (nums[mid] == 1) {
                mid++;  
            } else /*if (nums[mid] == 2)*/ {
                std::swap(nums[mid], nums[right--]);
            }
        }
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(1)
*/
```

### [912. Sort an Array](https://leetcode.com/problems/sort-an-array/)

#### tag - quick sort 这里一定要用 rand() 随机选择 pivot，不然会超时。quick sort 是前序遍历，merge sort 是后序遍历

#### quick sort

```cpp
class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return nums;
        }

        const int n = nums.size();
        int left = 0;
        int right = n - 1;

        quickSort(nums, left, right);

        return nums;
    }

private:
    void quickSort(std::vector<int>& nums, int left, int right) {
        // base case
        if (left >= right) {
            return;
        }

        int mid = partition(nums, left, right);
        quickSort(nums, left, mid - 1);
        quickSort(nums, mid + 1, right);
    }

    int partition(std::vector<int>& nums, int left, int right) {
        int randIndex = left + rand() % (right - left + 1);
        std::swap(nums[randIndex], nums[right]);

        int pivot = nums[right];
        int i = left;

        for (int j = left; j < right; ++j) {
            if (nums[j] < pivot) {
                std::swap(nums[i], nums[j]);
                ++i;
            }
        }

        std::swap(nums[i], nums[right]);

        return i;
    }
};

/*
Time Complexity: average: O(n * log(n)), worst case: O(n * n)
Space Complexity: O(1)
*/
```

#### merge sort

```cpp
class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return nums;
        }

        std::vector<int> temp(nums.size());

        mergeSort(nums, temp, 0, nums.size() - 1);

        return nums;
    }

    void mergeSort(std::vector<int>& nums, std::vector<int>& temp, int left, int right) {
        // base case
        if (left >= right) {
            return;
        }

        int mid = left + (right - left) / 2;

        mergeSort(nums, temp, left, mid);
        mergeSort(nums, temp, mid + 1, right);

        merge(nums, temp, left, mid, right);
    }

    void merge(std::vector<int>& nums, std::vector<int>& temp, int left, int mid, int right) {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            if (nums[i] < nums[j]) {
                temp[k++] = nums[i++];
            } else {
                temp[k++] = nums[j++];
            }
        }

        while (i <= mid) {
            temp[k++] = nums[i++];
        }

        while (j <= right) {
            temp[k++] = nums[j++];
        }

        for (int p = left; p <= right; ++p) {
            nums[p] = temp[p];
        }
    }
};

/*
Time Complexity: O(n * log(n))
Space Complexity: O(n)
*/
```

### [198. House Robber](https://leetcode.com/problems/house-robber/)

```cpp
class Solution {
public:
    int rob(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();

        // define dp table
        // dp[i] represents max money robbing first i houses nums[0...i - 1]
        std::vector<int> dp(n + 1, 0);
        // initialize dp table, base case
        dp[0] = 0;
        dp[1] = nums[0];

        for (int i = 2; i <= n; ++i) {
            dp[i] = std::max(dp[i - 2] + nums[i - 1], dp[i - 1]);
        }

        return dp.back();
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(n)
*/
```

### [1319. Number of Operations to Make Network Connected](https://leetcode.com/problems/number-of-operations-to-make-network-connected/)

#### tag - 一定要学会这道题的数学证明，可以把每个 connected component 看作森林里的一个 node，把森林看成一个图，所以至少需要 count - 1 才能连接起每个 connected component

#### dfs + adjacency list

```cpp
class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        // edge case
        if (n <= 0 || connections.size() < n - 1) {
            return -1;
        }

        // build a graph
        std::unordered_map<int, std::vector<int>> graph;

        for (const auto& connection : connections) {
            auto a = connection.front();
            auto b = connection.back();

            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        std::unordered_set<int> visited;
        int count = 0;

        for (int computer = 0; computer < n; ++computer) {
            if (visited.count(computer)) {
                continue;
            }

            ++count;
            dfs(graph, visited, computer);
        }

        return count - 1;
    }

private:
    void dfs(std::unordered_map<int, std::vector<int>>& graph, 
             std::unordered_set<int>& visited, 
             int computer) {
        // base case
        if (visited.count(computer)) {
            return;
        }

        visited.insert(computer);

        for (const auto neighbor : graph[computer]) {
            dfs(graph, visited, neighbor);
        }
    }
};

/*
Time Complexity: O(V + E), where V is n, E is connections.size()
Space Complexity: O(V + E)

clarify: can I connect a computer with itself?

count how many connected components do we have in this graph
*/
```

#### Union Find + Path Compression（路径压缩）+ Union by Size（按集合大小合并）

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root; // path compression
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        // edge case
        if (n <= 0 || connections.size() < n - 1) {
            return -1;
        }

        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
        
        int count = n;

        for (const auto& connection : connections) {
            const auto a = connection.front();
            const auto b = connection.back();

            if (unite(a, b)) {
                --count;
            }
        }

        return count - 1;
    }
};

/*
Time Complexity: O(V + E * alpha(V)) = nearly O(V + E), where V is n, E is connections.size(), alpha(V) is constant
Space Complexity: O(V)
*/
```

### [252. Meeting Rooms](https://leetcode.com/problems/meeting-rooms/)

#### tag - 很好的学习 sweep line 的题目，做 sweep line 最重要的是先画图，然后思路就出来了

#### sorting

```cpp
class Solution {
public:
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        // edge case
        if (intervals.size() <= 1) {
            return true;
        }

        std::sort(intervals.begin(), 
                  intervals.end(), 
                  [](const std::vector<int>& a, const std::vector<int>& b) {
            return a.front() < b.front();
        });

        for (int i = 1; i < intervals.size(); ++i) {
            const auto& prevInterval = intervals[i - 1];
            const auto& currentInterval = intervals[i];

            if (currentInterval.front() < prevInterval.back()) {
                return false;
            }
        }

        return true;
    }
};

/*
Time Complexity: O(n * log(n) + n) = O(n * log(n))
Space Complexity: O(log(n)), since std::sort() uses O(log(n)) auxiliary space
*/
```

#### sweep line

```cpp
class Solution {
public:
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        // edge case
        if (intervals.size() <= 1) {
            return true;
        }

        std::vector<std::pair<int, int>> events;

        for (const auto& interval : intervals) {
            events.push_back({interval.front(), 1});
            events.push_back({interval.back(), -1});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second < b.second; // make sure -1 is before 1
            }

            return a.first < b.first;
        });

        int activeMeeting = 0;

        for (const auto& [time, delta] : events) {
            activeMeeting += delta;

            if (activeMeeting > 1) {
                return false;
            }
        }

        return true;
    }
};

/*
Time Complexity: O(n * log(n) + n) = O(n * log(n))
Space Complexity: O(n + log(n)) = O(n)
*/
```

### [253. Meeting Rooms II](https://leetcode.com/problems/meeting-rooms-ii/)

#### tag - 跟 252. Meeting Rooms 一模一样

#### sweep line

```cpp
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
                // edge case
        if (intervals.size() <= 1) {
            return intervals.size();
        }

        std::vector<std::pair<int, int>> events;

        for (const auto& interval : intervals) {
            events.push_back({interval.front(), 1});
            events.push_back({interval.back(), -1});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second < b.second; // make sure -1 is before 1
            }

            return a.first < b.first;
        });

        int activeMeeting = 0;
        int maxActiveMeeting = INT_MIN;

        for (const auto& [time, delta] : events) {
            activeMeeting += delta;

            maxActiveMeeting = std::max(maxActiveMeeting, activeMeeting);
        }

        return maxActiveMeeting;
    }
};

/*
Time Complexity: O(n * log(n) + n) = O(n * log(n))
Space Complexity: O(n + log(n)) = O(n)
*/
```

### [2406. Divide Intervals Into Minimum Number of Groups](https://leetcode.com/problems/divide-intervals-into-minimum-number-of-groups/)

#### tag - 跟 252. Meeting Rooms 一模一样，就是证明有点难，建议直接画图证明给面试官看

#### sweep line

```cpp
class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        // edge case
        if (intervals.size() <= 1) {
            return intervals.size();
        }

        std::vector<std::pair<int, int>> events;
        for (const auto& interval : intervals) {
            events.push_back({interval.front(), 1});
            events.push_back({interval.back(), -1});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second > b.second; // make sure 1 is before -1
            }

            return a.first < b.first;
        });

        int overlappingInterval = 0;
        int maxOverlappingInterval = INT_MIN;

        for (const auto& [num, delta] : events) {
            overlappingInterval += delta;

            maxOverlappingInterval = std::max(maxOverlappingInterval, overlappingInterval);
        }

        return maxOverlappingInterval;
    }
};
```

### [1229. Meeting Scheduler](https://leetcode.com/problems/meeting-scheduler/)

#### tag - 这道题属于如何计算 intersect interval，还挺有意思

#### sweep line

```cpp
class Solution {
public:
    vector<int> minAvailableDuration(vector<vector<int>>& slots1, vector<vector<int>>& slots2, int duration) {
        // edge case
        if (slots1.empty() || slots2.empty() || duration <= 0) {
            return {};
        }

        std::vector<std::pair<int, int>> events;
        for (const auto& slot : slots1) {
            events.push_back({slot.front(), 1});
            events.push_back({slot.back(), -1});
        }
        for (const auto& slot : slots2) {
            events.push_back({slot.front(), 1});
            events.push_back({slot.back(), -1});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second < b.second;
            }

            return a.first < b.first;
        });

        int activeEvent = 0;
        int start = 0;

        for (const auto& [time, delta] : events) {
            if (delta == 1) {
                start = time;
            }

            if (activeEvent > 1 && delta == -1) {
                int end = time;
                if (end - start >= duration) {
                    return {start, start + duration};
                }
            }

            activeEvent += delta;
        }

        return {};
    }
};

/*
Time Complexity: O((m + n) * log(m + n)), where m is slots1.size(), n is slots2.size()
Space Complexity: O(m + n)
*/
```

### [986. Interval List Intersections](https://leetcode.com/problems/interval-list-intersections/)

#### tag - 好题，非常好的练习 sweep line 和 two pointer 的题目，两种解法都要会，做这种题最好的方式就是先画图，然后思路就很容易出来了

#### sweep line

```cpp
class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList, vector<vector<int>>& secondList) {
        // edge case
        if (firstList.empty() || secondList.empty()) {
            return {};
        }

        std::vector<std::pair<int, int>> events;
        for (const auto& interval : firstList) {
            events.push_back({interval.front(), 1});
            events.push_back({interval.back(), -1});
        }
        for (const auto& interval : secondList) {
            events.push_back({interval.front(), 1});
            events.push_back({interval.back(), -1});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second > b.second; // make sure 1 is before -1
            }

            return a.first < b.first;
        });

        std::vector<std::vector<int>> res;
        int activeEvent = 0;
        int start = 0;

        for (const auto& [time, delta] : events) {
            if (activeEvent == 1 && delta == 1) {
                start = time;
            }

            if (activeEvent == 2 && delta == -1) {
                int end = time;
                res.push_back({start, end});
            }

            activeEvent += delta;
        }

        return res;
    }
};

/*
Time Complexity: O((m + n) * log(m + n)), where m is firstList.size(), n is secondList.size()
Space Complexity: O(m + n)
*/
```

#### two pointers

```cpp
class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList, vector<vector<int>>& secondList) {
        // edge case
        if (firstList.empty() || secondList.empty()) {
            return {};
        }

        std::vector<std::vector<int>> res;

        int i = 0;
        int j = 0;

        while (i < firstList.size() && j < secondList.size()) {
            const auto& a = firstList[i];
            const auto& b = secondList[j];

            int start = std::max(a.front(), b.front());
            int end = std::min(a.back(), b.back());

            if (start <= end) {
                res.push_back({start, end});
            }

            if (a.back() <= b.back()) {
                ++i;
            } else {
                ++j;
            }
        }

        return res;
    }
};

/*
Time Complexity: O(m + n), where m is firstList.size(), n is secondList.size()
Space Complexity: O(1)
*/
```

### [1094. Car Pooling](https://leetcode.com/problems/car-pooling/)

#### tag - 经典题，不过挺简单的，用 sweep line 的时候注意下可以把 1, -1 直接替换成 trip[0], -trip[0] 更直观。difference array 的解法值得掌握。

#### sweep line

```cpp
class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        // edge case
        if (trips.empty() || capacity <= 0) {
            return false;
        }

        std::vector<std::pair<int, int>> events;
        for (const auto& trip : trips) {
            events.push_back({trip[1], trip[0]});
            events.push_back({trip[2], -trip[0]});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second < b.second; // make sure -1 is before 1
            }

            return a.first < b.first;
        });

        int currentCapacity = 0;

        for (const auto& [time, delta] : events) {
            currentCapacity += delta;

            if (currentCapacity > capacity) {
                return false;
            }
        }

        return true;
    }
};

/*
Time Complexity: O(n * log(n) + n) = O(n * log(n)), where n is trips.size()
Space Complexity: O(n + log(n)) = O(n)
*/
```

#### difference array

```cpp
class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        // edge case
        if (trips.empty() || capacity <= 0) {
            return false;
        }

        std::vector<int> diff(1001, 0);

        for (const auto& trip : trips) {
            const auto& carCapacity = trip[0];
            const auto& from = trip[1];
            const auto& to = trip[2];

            diff[from] += carCapacity;
            diff[to] -= carCapacity;
        }

        int currentCapacity = 0;

        for (const auto delta : diff) {
            currentCapacity += delta;

            if (currentCapacity > capacity) {
                return false;
            }
        }

        return true;
    }
};

/*
Time Complexity: O(n), where n is trips.size()
Space Complexity: O(1001) = O(1)
*/
```

### [224. Basic Calculator](https://leetcode.com/problems/basic-calculator/)

#### tag - 好题，经典，而且感觉特别容易被考到，多背多做

```cpp
class Solution {
public:
    int calculate(string s) {
        // edge case
        if (s.empty()) {
            return 0;
        }

        std::stack<std::pair<long long, int>> stk; // <prevRes, prevSign>
        long long res = 0;
        int sign = 1;
        int n = s.size();

        for (int i = 0; i < n; ++i) {
            if (std::isdigit(s[i])) {
                long long num = 0;
                while (i < n && std::isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    ++i;
                }

                res += sign * num;
                --i; // since outer loop will do ++i
            } else if (s[i] == '+') {
                sign = 1;
            } else if (s[i] == '-') {
                sign = -1;
            } else if (s[i] == '(') {
                stk.push({res, sign});

                res = 0;
                sign = 1;
            } else if (s[i] == ')') {
                const auto [prevRes, prevSign] = stk.top();
                stk.pop();

                res = prevRes + prevSign * res;
            }
        }

        return static_cast<int>(res);
    }
};

/*
Time Complexity: O(n)
Space Complexity: worst case: O(n / 2) = O(n)
*/
```

### [366. Find Leaves of Binary Tree](https://leetcode.com/problems/find-leaves-of-binary-tree/)

#### tag - 好题，postorder DFS，height 为 0 的放在 res[0]

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    int getHeight(TreeNode* root, std::vector<std::vector<int>>& res) {
        if (!root) {
            return -1;
        }

        auto leftHeight = getHeight(root->left, res);
        auto rightHeight = getHeight(root->right, res);

        auto height = std::max(leftHeight, rightHeight) + 1;
        if (res.size() == height) {
            res.resize(height + 1);
        }
        res[height].push_back(root->val);

        return height;
    }

public:
    vector<vector<int>> findLeaves(TreeNode* root) {
        // edge case
        if (!root) {
            return {};
        }

        std::vector<std::vector<int>> res;

        getHeight(root, res);

        return res;
    }
};

/*
res[h] contains all nodes with height h.

Time Complexity: O(n), where n is the size of nodes
Space Complexity: O(h), in average, h = log(n), in worst case, h = n
*/
```

### [5. Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)

#### tag - 判断使用 dp[i] 还是 dp[i][j]，关键不是看题目给的是一维数组还是二维数组，而是看：描述一个子问题，需要几个独立变化的参数。另外在 dp state transition 中，如果 dp[i] 依赖 dp[i - 1]，就从左到右遍历，如果 dp[i] 依赖 dp[i + 1]，就从右到左遍历

```cpp
class Solution {
public:
    string longestPalindrome(string s) {
        // edge case
        if (s.empty()) {
            return "";
        }

        const int n = s.size();

        // define dp table
        // dp[i][j] represents if s[i...j] is a palindromic
        std::vector<std::vector<bool>> dp(n, std::vector(n, false));

        // initial dp table
        for (int i = 0; i < n; ++i) {
            dp[i][i] = true;
        }

        int start = 0;
        int maxLen = 1;

        // dp state transition
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i + 1; j < n; ++j) {
                if (j - i <= 2 && s[i] == s[j]) {
                    dp[i][j] = true;

                    if (j - i + 1 > maxLen) {
                        start = i;
                        maxLen = j - i + 1;
                    }
                } else if (j - i > 2 && s[i] == s[j] && dp[i + 1][j - 1]) {
                    dp[i][j] = true;

                    if (j - i + 1 > maxLen) {
                        start = i;
                        maxLen = j - i + 1;
                    }
                }
            }
        }

        return s.substr(start, maxLen);
    }
};

/*
Time Complexity: O(n^2)
Space Complexity: O(n^2)
*/
```

### [124. Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/)

#### tag - 好题，思路可以背下来，postorder traversal. Returns the maximum sum of a downward path starting at the current node, including the current node itself.

#### original version

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    int maxPathSumStartingAtRoot(TreeNode* root, int& maxSum) {
        // base case
        if (!root) {
            return 0;
        }

        maxSum = std::max(maxSum, root->val);

        if (!root->left && !root->right) {
            return root->val;
        }

        int left = maxPathSumStartingAtRoot(root->left, maxSum);
        int right = maxPathSumStartingAtRoot(root->right, maxSum);

        if (root->left && root->right) {
            maxSum = std::max(maxSum, root->val + left + right);
            maxSum = std::max(maxSum, root->val + left);
            maxSum = std::max(maxSum, root->val + right);

            return std::max(root->val, root->val + std::max(left, right));
        }

        if (root->left) {
            maxSum = std::max(maxSum, root->val + left);

            return std::max(root->val, root->val + left);
        } else /*if (root->right)*/ {
            maxSum = std::max(maxSum, root->val + right);

            return std::max(root->val, root->val + right);
        }
    }

public:
    int maxPathSum(TreeNode* root) {
        // edge case
        if (!root) {
            return 0;
        }

        int maxSum = INT_MIN;
        maxPathSumStartingAtRoot(root, maxSum);
        return maxSum;
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(h), where h is the height of the tree, in the average case, h = log(n), in the worst case, h = n
*/
```

#### optimization version

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    int maxPathSumStartingAtRoot(TreeNode* root, int& maxSum) {
        // base case
        if (!root) {
            return 0;
        }

        int left = std::max(0, maxPathSumStartingAtRoot(root->left, maxSum));
        int right = std::max(0, maxPathSumStartingAtRoot(root->right, maxSum));

        maxSum = std::max(maxSum, root->val + left + right);

        return root->val + std::max(left, right);
    }

public:
    int maxPathSum(TreeNode* root) {
        // edge case
        if (!root) {
            return 0;
        }

        int maxSum = INT_MIN;
        maxPathSumStartingAtRoot(root, maxSum);
        return maxSum;
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(h), where h is the height of the tree, in the average case, h = log(n), in the worst case, h = n
*/
```

### [1943. Describe the Painting](https://leetcode.com/problems/describe-the-painting/)

#### tag - 这题可以用 sweep line 或者 difference array 做。对于扫描线问题，如果要求返回每段连续区间对应的状态，可以采用：

```cpp
for (const auto& [pos, delta] : events) {
    // 1. Process the interval [prev, pos)

    // 2. Advance the sweep line
    prev = pos;

    // 3. Apply the current event
    curSum += delta;
}
```

```shell
SWEEP LINE — Data Structure Selection
=====================================

Sweep Line
│
├── 1. Event Storage（如何存储事件）
│   │
│   ├── 能否安全地聚合同一坐标的事件？
│   │   │
│   │   ├── YES：聚合不会丢失必要信息
│   │   │   │
│   │   │   ├── 坐标范围较小
│   │   │   │   └── std::vector<int> diff
│   │   │   │       Time:  O(n + U)
│   │   │   │       Space: O(U)
│   │   │   │
│   │   │   └── 坐标范围较大 / 稀疏
│   │   │       └── std::map<int, long long> diff
│   │   │           Time:  O(n log k)
│   │   │           Space: O(k)
│   │   │
│   │   └── NO：必须保留原始事件信息
│   │       └── std::vector<Event> events
│   │           Time:  O(n log n)
│   │           Space: O(n)
│   │
│   └── vector events 是通用方案
│       无论能否安全聚合，都可以使用
│
│
└── 2. State Maintenance（如何维护当前状态）
    │
    ├── Count / Sum
    │   └── int / long long
    │       e.g. Meeting Rooms II
    │            Car Pooling
    │            Describe the Painting
    │
    ├── Active Elements
    │   └── set / unordered_set
    │       e.g. 人员排班切分
    │
    ├── Maximum / Minimum
    │   └── multiset / priority_queue
    │       e.g. The Skyline Problem
    │
    └── Complex Range State
        └── Segment Tree
            e.g. Rectangle Area II


NOTATION
--------
n = number of intervals
k = number of distinct event positions
U = size of the coordinate range


KEY PRINCIPLES
--------------
1. Sweep Line = Ordered Event Processing + State Maintenance

2. vector events : preserve individual events
   map diff      : aggregate sparse events
   vector diff   : aggregate dense events

3. Event storage and state maintenance are independent.

4. Aggregate events only when no necessary information is lost.

5. Use long long when accumulated values may overflow int.
```

#### sweep line

```cpp
class Solution {
public:
    vector<vector<long long>> splitPainting(vector<vector<int>>& segments) {
        // edge case
        if (segments.empty()) {
            return {};
        }

        std::vector<std::pair<int, int>> events; // <pos, delta>
        for (const auto& segment : segments) {
            const auto& start = segment[0];
            const auto& end = segment[1];
            const auto& color = segment[2];

            events.push_back({start, color});
            events.push_back({end, -color});
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            if (a.first == b.first) {
                return a.second < b.second; // make sure -color is before than color
            }

            return a.first < b.first;
        });

        std::vector<std::vector<long long>> res;
        long long curSum = 0;
        int start = events[0].first;

        for (const auto& [pos, delta] : events) {
            if (start != pos && curSum > 0) {
                int end = pos;
                res.push_back({start, end, curSum});
            }
            
            curSum += delta;
            start = pos;
        }

        return res;
    }
};

/*
Time Complexity: O(n * log(n)), where n is segments.size()
Space Complexity: O(n)
*/
```

#### difference array

```cpp
class Solution {
public:
    vector<vector<long long>> splitPainting(vector<vector<int>>& segments) {
        // edge case
        if (segments.empty()) {
            return {};
        }

        // build a difference array, using map here since the pos is very sparse
        std::map<int, long long> diff; // key: pos, val: mix color delta
        for (const auto& segment : segments) {
            const auto start = segment[0];
            const auto end = segment[1];
            const auto color = segment[2];

            diff[start] += color;
            diff[end] -= color;
        }

        std::vector<std::vector<long long>> res;
        int prevPos = diff.begin()->first;
        long long curSum = 0;

        for (const auto& [pos, delta] : diff) {
            if (pos != prevPos && curSum > 0) {
                res.push_back({prevPos, pos, curSum});
            }

            prevPos = pos;
            curSum += delta;
        }

        return res;
    }
};

/*
Time Complexity: O(n * log(n)), where n is segments.size()
Space Complexity: O(n)
*/
```

### [149. Max Points on a Line](https://leetcode.com/problems/max-points-on-a-line/)

#### tag - 小众题，不太会做，直接背答案吧

```cpp
class Solution {
private:
    struct PairHash {
        size_t operator()(const std::pair<int, int>& p) const {
            size_t h1 = hash<int>{}(p.first);
            size_t h2 = hash<int>{}(p.second);
            return h1 ^ (h2 << 1);
        }
    };

public:
    int maxPoints(vector<vector<int>>& points) {
        const int n = points.size();

        // edge case
        if (n <= 2) {
            return n;
        }

        int res = 0;

        for (int i = 0; i < n; ++i) {
            std::unordered_map<std::pair<int, int>, int, PairHash> slopes;
            int maxCount = 0;

            for (int j = 0; j < n; ++j) {
                if (j == i) {
                    continue;
                }

                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                int divisor = std::gcd(std::abs(dx), std::abs(dy));
                dx /= divisor;
                dy /= divisor;

                if (dx < 0) {
                    dx = -dx;
                    dy = -dy;
                }

                if (dx == 0) {
                    dy = 1;
                }
                if (dy == 0) {
                    dx = 1;
                }

                int count = ++slopes[{dx, dy}];
                maxCount = std::max(maxCount, count);
            }

            res = std::max(res, maxCount + 1);
        }

        return res;
    }
};

/*
Time Complexity: O(n * n * log(C)), where n is points.size(), C is the maximum absolute coordinate difference
Space Complexity: O(n)
*/
```

### [733. Flood Fill](https://leetcode.com/problems/flood-fill/)

#### tag - 重点注意 bfs 的空间复杂度分析，最坏情况下应该是 O(m * n)，O(min(m, n)) 这个说法流传很广，很多题解都这么写，面试时如果对方提到它，你可以说明它只是无障碍网格下的界。

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        const int m = image.size();
        const int n = image[0].size();

        auto originalColor = image[sr][sc];

        // edge case
        if (originalColor == color) {
            return image;
        }

        std::queue<std::pair<int, int>> q;
        q.push({sr, sc});
        image[sr][sc] = color;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            for (const auto& [dx, dy] : directions) {
                auto nextX = cur.first + dx;
                auto nextY = cur.second + dy;

                if (nextX < 0 || nextX >= m ||
                    nextY < 0 || nextY >= n ||
                    image[nextX][nextY] != originalColor) {
                    continue;
                }

                q.push({nextX, nextY});
                image[nextX][nextY] = color;
            }
        }

        return image;
    }
};

/*
grid:
1 1 1 1 1 1 1 1 ...
1 1 1 1 1 1 1 1 ...
1 1 1 1 1 1 1 1 ...

bfs, O(min(m, n)):
0 1 2 3 [4] 5 6 ...
1 2 3 [4] 5 6 7 ...
2 3 [4] 5 6 7 8 ...

grid:
1 0 0 0 1 0 0 0 1 0 0 0 1
1 0 0 0 1 0 0 0 1 0 0 0 1
1 1 1 1 1 0 0 0 1 1 1 1 1
1 0 1 0 1 0 0 0 1 0 1 0 1
1 0 1 0 1 0 0 0 1 0 1 0 1
0 0 1 0 0 0 0 0 0 0 1 0 0
0 0 1 1 1 1 1 1 1 1 1 0 0
0 0 1 0 0 0 0 0 0 0 1 0 0
1 0 1 0 1 0 0 0 1 0 1 0 1
1 0 1 0 1 0 0 0 1 0 1 0 1
1 1 1 1 1 0 0 0 1 1 1 1 1
1 0 0 0 1 0 0 0 1 0 0 0 1
1 0 0 0 1 0 0 0 1 0 0 0 1

bfs, O(m * n):
12  .  .  . 12  .  .  . 12  .  .  . 12
11  .  .  . 11  .  .  . 11  .  .  . 11
10  9  8  9 10  .  .  . 10  9  8  9 10
11  .  7  . 11  .  .  . 11  .  7  . 11
12  .  6  . 12  .  .  . 12  .  6  . 12
 .  .  5  .  .  .  .  .  .  .  5  .  .
 .  .  4  3  2  1  S  1  2  3  4  .  .
 .  .  5  .  .  .  .  .  .  .  5  .  .
12  .  6  . 12  .  .  . 12  .  6  . 12
11  .  7  . 11  .  .  . 11  .  7  . 11
10  9  8  9 10  .  .  . 10  9  8  9 10
11  .  .  . 11  .  .  . 11  .  .  . 11
12  .  .  . 12  .  .  . 12  .  .  . 12

Time Complexity: O(m * n)
Space Complexity: O(m * n) in worst case
*/
```

### [305. Number of Islands II](https://leetcode.com/problems/number-of-islands-ii/)

#### tag - 好题，值得重复做。第一次遇到 Dynamic Connectivity（动态连通性）/Dynamic Union Find（动态激活节点）。使用 parent[id] == -1 判断当前位置是否为水。200 是静态网格，305 是动态网格。但更准确地说，并不是 200 不需要判断水，而是 200 可以直接通过 grid 判断水，而 305 的实现选择通过 parent 判断水。

#### Dynamic Connectivity（动态连通性）/Dynamic Union Find（动态激活节点）

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        // edge case
        if (m <= 0 || n <= 0 || positions.empty()) {
            return {};
        }

        const int l = m * n;

        // initialize union find
        parent.resize(l, -1); // -1 means water
        size.resize(l, 1);

        int count = 0;
        std::vector<int> res;

        for (const auto& position : positions) {
            const int r = position.front();
            const int c = position.back();
            int id = r * n + c;

            if (parent[id] != -1) {
                res.push_back(count);
                continue;
            }

            parent[id] = id;
            ++count;

            for (const auto& [dx, dy] : directions) {
                auto x = r + dx;
                auto y = c + dy;

                if (x < 0 || x >= m ||
                    y < 0 || y >= n) {
                    continue;
                }

                int neighborId = x * n + y;

                if (parent[neighborId] == -1) {
                    continue;
                }

                if (unite(id, neighborId)) {
                    --count;
                }
            }

            res.push_back(count);
        }
        
        return res;
    }
};

/*
Time Complexity: O(m * n + k * alpha(m * n))
Space Complexity: O(m * n)
*/
```

### [2812. Find the Safest Path in a Grid](https://leetcode.com/problems/find-the-safest-path-in-a-grid/)

#### TLE version, 思路是先用 multi-source bfs 拿到所有 distance，然后用 backtrack 枚举所有从 [0, 0] 到 [n - 1, n - 1] 的路径，但会超时

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

    void backtrack(std::vector<std::vector<int>>& grid,
                   int r, int c,
                   int minDist, int& maxFactor) {
        minDist = std::min(minDist, grid[r][c]);

        const int n = grid.size();

        if (r == n - 1 && c == n - 1) {
            maxFactor = std::max(maxFactor, minDist);
            return;
        }

        auto originalVal = grid[r][c];
        grid[r][c] = -1;

        for (const auto& [dx, dy] : directions) {
            int x = r + dx;
            int y = c + dy;

            if (x < 0 || x >= n ||
                y < 0 || y >= n) {
                continue;
            }

            if (grid[x][y] == -1) {
                continue;
            }

            backtrack(grid, x, y, minDist, maxFactor);
        }

        grid[r][c] = originalVal;
    }

public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty() || grid.size() != grid[0].size()) {
            return -1;
        }

        const int n = grid.size();

        if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) {
            return 0;
        }

        std::queue<std::pair<int, int>> q;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 1) {
                    q.push({i, j});
                    grid[i][j] = 0;
                } else {
                    grid[i][j] = -1;
                }
            }
        }

        int steps = 1;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto [r, c] = q.front();
                q.pop();

                for (const auto& [dx, dy] : directions) {
                    int x = r + dx;
                    int y = c + dy;

                    if (x < 0 || x >= n ||
                        y < 0 || y >= n) {
                        continue;
                    }

                    if (grid[x][y] != -1) {
                        continue;
                    }

                    grid[x][y] = steps;
                    q.push({x, y});
                }
            }

            ++steps;
        }

        int minDist = INT_MAX;
        int maxFactor = INT_MIN;

        backtrack(grid, 0, 0, minDist, maxFactor);

        return maxFactor;
    }
};
```

### [973. K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/)

#### tag - quick select 中的 target 要等于 k - 1，因为数组一般是 0-indexed 的

#### max heap

```cpp
class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        // edge case
        if (points.empty() || k <= 0) {
            return {};
        }

        using T = std::pair<int, int>;

        // max heap
        auto cmp = [](const T& a, const T& b) {
            return a.first * a.first + a.second * a.second < b.first * b.first + b.second * b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq(cmp);

        for (const auto& point : points) {
            int x = point.front();
            int y = point.back();

            pq.push({x, y});

            if (pq.size() > k) {
                pq.pop();
            }
        }

        std::vector<std::vector<int>> res;

        while (!pq.empty()) {
            auto point = pq.top();
            pq.pop();

            res.push_back({point.first, point.second});
        }

        return res;
    }
};

/*
Time Complexity: O(n * log(k) + k * log(k)) = O((n + k) * log(k)), where n is points.size()
Space Complexity: O(k)
*/
```

#### quick select

```cpp
class Solution {
private:
    int distance(const vector<int>& point) {
        return point[0] * point[0] + point[1] * point[1];
    }

    int partition(std::vector<std::vector<int>>& points, int left, int right) {
        int randPivot = left + rand() % (right - left + 1);
        std::swap(points[randPivot], points[right]);

        int pivot = distance(points[right]);
        int i = left;

        for (int j = left; j < right; ++j) {
            if (distance(points[j]) < pivot) {
                std::swap(points[i], points[j]);
                ++i;
            }
        }

        std::swap(points[i], points[right]);
        return i;
    }

public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        // edge case
        if (points.empty() || k <= 0) {
            return {};
        }

        const int n = points.size();

        int left = 0;
        int right = n - 1;
        const int target = k - 1; // since points is 0-indexed
        
        while (left <= right) {
            auto pivotIndex = partition(points, left, right);

            if (pivotIndex == target) {
                return std::vector<std::vector<int>>(points.begin(), points.begin() + k);
            } else if (pivotIndex > target) {
                right = pivotIndex - 1;
            } else /*if (pivotIndex < target)*/ {
                left = pivotIndex + 1;
            }
        }

        return {};
    }
};

/*
Time Complexity: O(n), in worst case, O(n * n), where n is points.size()
Space Complexity: O(k)
*/
```

### [1101. The Earliest Moment When Everyone Become Friends](https://leetcode.com/problems/the-earliest-moment-when-everyone-become-friends/)

#### tag - 注意 count == 1 的时候连通分量只有一个，也就是这道题出答案的时候

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        // edge case
        if (logs.empty() || n < 0) {
            return -1;
        }

        // initialize union find
        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        std::sort(logs.begin(), 
                  logs.end(), 
                  [](const std::vector<int>& a, const std::vector<int>& b) {
            return a.front() < b.front();
        });

        int count = n;

        for (const auto& log : logs) {
            const auto timestamp = log[0];
            const auto a = log[1];
            const auto b = log[2];

            if (!unite(a, b)) {
                continue;
            }

            --count;

            if (count == 1) {
                return timestamp;
            }
        }

        return -1;
    }
};

/*
Time Complexity: O(n + k * log(k) + k * alpha(n)), where k is logs.size()
Space Complexity: O(n)
*/
```

### [1971. Find if Path Exists in Graph](https://leetcode.com/problems/find-if-path-exists-in-graph/)

#### tag - 简单题，可以用 bfs/dfs/union find 做，用 union find 的时候要用 find(source) == find(destination) 比较，而不是 parent[source] == parent[destination]

#### bfs

```cpp
class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        // edge case
        if (n <= 0) {
            return false;
        }

        if (source == destination) {
            return true;
        }

        if (edges.empty()) {
            return false;
        }

        // build an undirected adjacency list
        std::vector<std::vector<int>> graph(n);
        for (const auto& edge : edges) {
            auto u = edge.front();
            auto v = edge.back();

            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        std::queue<int> q;
        std::vector<bool> visited(n + 1, false);

        q.push(source);
        visited[source] = true;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            for (const auto neighbor : graph[cur]) {
                if (visited[neighbor]) {
                    continue;
                }

                if (neighbor == destination) {
                    return true;
                }

                q.push(neighbor);
                visited[neighbor] = true;
            }
        }

        return false;
    }
};

/*
Time Complexity: O(V + E), where V is n, E is edges.size()
Space Complexity: O(V + E)
*/
```

#### union find

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root; // path compression
        return root;
    }

    bool unite(int a, int b) {
        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        // edge case
        if (n <= 0) {
            return false;
        }

        if (source == destination) {
            return true;
        }

        if (edges.empty()) {
            return false;
        }

        // initialize union find
        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (const auto& edge : edges) {
            const auto u = edge.front();
            const auto v = edge.back();

            unite(u, v);
        }

        return find(source) == find(destination);
    }
};

/*
Time Complexity: O(V + E * alpha(V)), where V is n, E is edges.size()
Space Complexity: O(V)
*/
```

### [743. Network Delay Time](https://leetcode.com/problems/network-delay-time/)

#### tag - 好题，经典。第一次学习并使用 Dijkstra 算法，有趣。注意 if (curDist > dist[cur]) and if (newDist < dist[neighbor]) 这些边界条件，使用 if (curDist > dist[cur]) 是因为只拒绝更差的，等于意味着当前数据依然有效。如果写 if (curDist >= dist[cur]) 连第一次进入循环都会跳过，因为 0 == 0；使用 if (curDist > dist[cur]) 是因为只有找到更好的路径，才值得更新并重新入队，An equally short path doesn't improve the result, and pushing it again would lead to redundant processing，会使 count 再加 1，导致结果不对；以及在算时间复杂度中，pq 里最多可以存 E 个元素，因为我们使用 lazy deletion，相同的 V 可以重复进入 pq，所以 pq 里的元素是可以超过 V 的，可以让 AI 帮忙举例子

```cpp
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // edge case
        if (times.empty() || n <= 0 || k <= 0) {
            return -1;
        }

        // build a directed adjacency list
        std::vector<std::vector<std::pair<int, int>>> graph(n + 1);
        for (const auto& time : times) {
            const auto u = time[0];
            const auto v = time[1];
            const auto w = time[2];

            graph[u].push_back({v, w});
        }

        std::vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        using T = std::pair<int, int>; // key: distance, value: node
        std::priority_queue<T, std::vector<T>, std::greater<T>> pq; // min heap

        pq.push({0, k});

        while (!pq.empty()) {
            auto [d, curNode] = pq.top();
            pq.pop();

            if (d > dist[curNode]) {
                continue;
            }

            for (const auto& [neighbor, w] : graph[curNode]) {
                int newD = d + w;

                // relaxation
                if (newD < dist[neighbor]) {
                    dist[neighbor] = newD;
                    pq.push({newD, neighbor});
                }
            }
        }

        int res = 0;

        for (int i = 1; i <= n; ++i) {
            if (dist[i] == INT_MAX) {
                return -1;
            }

            res = std::max(res, dist[i]);
        }

        return res;
    }
};

/*
Time Complexity: O(V + E + V + E * log(E)) = O(V + E * log(E)), where V is n, E is times.size()
Space Complexity: O(V + E + V + E) = O(V + E)
*/
```

### [1514. Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/)

#### tag - 注意这道题要用 max heap，因为算的是 Maximum Probability，所以 pq 选择 min heap 还是 max heap 需要视情况而定，而且这道题可以在出堆时做 early return，当 end_node 第一次有效出堆时，就已经找到了最大成功概率，注意是出堆

```cpp
class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int startNode, int endNode) {
        // edge case
        if (n <= 0 || 
            edges.size() != succProb.size() ||
            startNode < 0 || startNode >= n ||
            endNode < 0 || endNode >= n) {
            return 0;
        }

        using T = std::pair<int, double>;

        // build an undirected adjacency list
        std::vector<std::vector<T>> graph(n);
        for (int i = 0; i < edges.size(); ++i) {
            const auto a = edges[i].front();
            const auto b = edges[i].back();
            const auto prob = succProb[i];
            
            graph[a].push_back({b, prob});
            graph[b].push_back({a, prob});
        }

        std::vector<double> probs(n, 0);
        probs[startNode] = 1;

        auto cmp = [](const T& a, const T& b) {
            return a.second < b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq(cmp);
        pq.push({startNode, 1});

        while (!pq.empty()) {
            auto [cur, curProb] = pq.top();
            pq.pop();

            if (curProb < probs[cur]) {
                continue;
            }

            if (cur == endNode) {
                return probs[cur];
            }

            for (const auto& [neighbor, nrighborProb] : graph[cur]) {
                auto newProb = curProb * nrighborProb;

                if (newProb > probs[neighbor]) {
                    probs[neighbor] = newProb;
                    pq.push({neighbor, newProb});
                }
            }
        }

        return 0;
    }
};

/*
Time Complexity: O(V + E + V + E * log(E)) = O(V + E * log(E)), where V is n, E is edges.size()
Space Complexity: O(V + E)
*/
```

### [1631. Path With Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/)

#### tag - 在 matrix 上做 Dijkstra，注意下这道题如何算时间复杂度。而且这道题是 min max mixed 的，挺有意思，适合多做几次

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        // edge case
        if (heights.empty() || heights[0].empty()) {
            return -1;
        }

        const int m = heights.size();
        const int n = heights[0].size();

        std::vector<std::vector<int>> efforts(m, std::vector<int>(n, INT_MAX));
        efforts[0][0] = 0;

        using T = std::pair<int, std::pair<int, int>>; // first: minEffort, second: cell
        std::priority_queue<T, std::vector<T>, std::greater<T>> pq; // min heap
        pq.push({0, {0, 0}});

        while (!pq.empty()) {
            const auto [minEffort, curCell] = pq.top();
            pq.pop();

            const auto [r, c] = curCell;

            if (minEffort > efforts[r][c]) {
                continue;
            }

            if (r == (m - 1) && c == (n - 1)) {
                return minEffort;
            }

            for (const auto& [dx, dy] : directions) {
                const auto x = r + dx;
                const auto y = c + dy;

                if (x < 0 || x >= m ||
                    y < 0 || y >= n) {
                    continue;
                }

                auto newEffort = std::max(minEffort, std::abs(heights[x][y] - heights[r][c]));
                if (newEffort < efforts[x][y]) {
                    efforts[x][y] = newEffort;
                    pq.push({newEffort, {x, y}});
                }
            }
        }

        return -1;
    }
};

/*
Time Complexity: O(V + E * log(E)) = O(m * n * log(m * n)), where V is m * n, E is m * (n - 1) + n * (m - 1) = 2 * m * n - m - n
Space Complexity: O(m * n)
*/
```

### [2290. Minimum Obstacle Removal to Reach Corner](https://leetcode.com/problems/minimum-obstacle-removal-to-reach-corner/)

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

public:
    int minimumObstacles(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid[0].empty()) {
            return -1;
        }

        const int m = grid.size();
        const int n = grid[0].size();

        std::vector<std::vector<int>> obstacles(m, std::vector<int>(n, INT_MAX));
        obstacles[0][0] = grid[0][0];

        using T = std::tuple<int, int, int>; // first: obstacles, second: i, third: j
        std::priority_queue<T, std::vector<T>, std::greater<T>> pq; // min heap
        pq.push({obstacles[0][0], 0, 0});

        while (!pq.empty()) {
            const auto [curObstacles, r, c] = pq.top();
            pq.pop();

            if (curObstacles > obstacles[r][c]) {
                continue;
            }

            if (r == m - 1 && c == n - 1) {
                return curObstacles;
            }

            for (const auto& [dx, dy] : directions) {
                const auto x = r + dx;
                const auto y = c + dy;

                if (x < 0 || x >= m ||
                    y < 0 || y >= n) {
                    continue;
                }

                auto newObstacles = curObstacles + grid[x][y];

                if (newObstacles < obstacles[x][y]) {
                    obstacles[x][y] = newObstacles;
                    pq.push({obstacles[x][y], x, y});
                }
            }
        }

        return -1;
    }
};

/*
Time Complexity: O(m * n * log(m * n))
Space Complexity: O(m * n)
*/
```

### [9. Palindrome Number](https://leetcode.com/problems/palindrome-number/)

#### string

```cpp
class Solution {
public:
    bool isPalindrome(int x) {
        // edge case
        if (x >= 0 && x <= 9) {
            return true;
        }

        if (x < 0) {
            return false;
        }

        std::string str = std::to_string(x);

        const int n = str.size();

        int left = 0;
        int right = n - 1;

        while (left < right) {
            if (str[left] != str[right]) {
                return false;
            }

            ++left;
            --right;
        }

        return true;
    }
};
```

#### math

```cpp
class Solution {
public:
    bool isPalindrome(int x) {
        // edge case
        if (x / 10 == 0 && x >= 0) {
            return true;
        }

        if (x < 0 || (x % 10 == 0 && x != 0)) {
            return false;
        }

        int reverse = 0;
        while (x > reverse) {
            reverse = reverse * 10 + x % 10;
            x /= 10;
        }

        return x == reverse || x == reverse / 10;
    }
};
```

### [690. Employee Importance](https://leetcode.com/problems/employee-importance/)

```cpp
/*
// Definition for Employee.
class Employee {
public:
    int id;
    int importance;
    vector<int> subordinates;
};
*/

class Solution {
private:
    void dfs(const std::unordered_map<int, Employee*>& employeesMap, Employee* employee, int& res) {
        res += employee->importance;

        for (const auto& subordinateId : employee->subordinates) {
            if (employeesMap.count(subordinateId)) {
                dfs(employeesMap, employeesMap.at(subordinateId), res);
            }
        }
    }

public:
    int getImportance(vector<Employee*> employees, int id) {
        // edge case
        if (employees.empty()) {
            return 0;
        }

        std::unordered_map<int, Employee*> employeesMap;

        for (const auto& employee : employees) {
            employeesMap[employee->id] = employee;
        }

        int res = 0;

        if (employeesMap.count(id)) {
            dfs(employeesMap, employeesMap.at(id), res);
        }

        return res;
    }
};

/*
Time Complexity: O(n), where n is employees.size()
Space Complexity: O(n)
*/
```

### [3076. Shortest Uncommon Substring in an Array](https://leetcode.com/problems/shortest-uncommon-substring-in-an-array/)

#### tag - 无聊的题，暴力枚举，纯考数据结构，注意 for (int j = i + 1; j <= str.size(); ++j) 这句里是 j <= str.size() 而不是 j < str.size()

```cpp
class Solution {
public:
    vector<string> shortestSubstrings(vector<string>& arr) {
        // edge case
        if (arr.empty()) {
            return {};
        }

        std::unordered_map<std::string, int> owner; // key: sub, value: index, -1 means this sub belongs to many strs

        for (int index = 0; index < arr.size(); ++index) {
            const auto& str = arr[index];
            std::unordered_set<std::string> strs;

            for (int i = 0; i < str.size(); ++i) {
                for (int j = i + 1; j <= str.size(); ++j) {
                    strs.insert(str.substr(i, j - i));
                }
            }

            for (const auto& s : strs) {
                if (owner.count(s)) {
                    owner[s] = -1;
                } else {
                    owner[s] = index;
                }
            }
        }

        std::vector<std::string> res(arr.size());

        for (const auto& [newSub, i] : owner) {
            if (i == -1) {
                continue;
            }

            const auto& prevSub = res[i];

            if (prevSub.empty() ||
                newSub.size() < prevSub.size() ||
                (newSub.size() == prevSub.size() && newSub < prevSub)) {
                res[i] = newSub;
            }
        }

        return res;
    }
};

/*
Time Complexity: O(n * m^3), where n is arr.size(), m is max size of strs
Space Complexity: O(n * m^3)
*/
```

### [2366. Minimum Replacements to Sort the Array](https://leetcode.com/problems/minimum-replacements-to-sort-the-array/)

#### tag - 好题，思路很新奇，从右往左遍历，注意 cpp 向上取整公式 int pieces = (nums[i] + bound - 1) / bound;

```cpp
class Solution {
public:
    long long minimumReplacement(vector<int>& nums) {
        // edge case
        if (nums.size() <= 1) {
            return 0;
        }

        const int n = nums.size();
        long long totalOperations = 0;
        int bound = nums.back();

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] > bound) {
                int pieces = (nums[i] + bound - 1) / bound;
                totalOperations += pieces - 1;
                bound = nums[i] / pieces;
            } else {
                bound = nums[i];
            }
        }

        return totalOperations;
    }
};

/*
Time Complexity: O(n)
Space Complexity: O(1)
*/
```

### [1258. Synonymous Sentences](https://leetcode.com/problems/synonymous-sentences/)

#### tag - 又是超长的无聊题，涉及到多个数据结构，union find + backtrack，注意下 cpp split string by space 的方法。new version 里在 union find 里直接用了 std::string 作为合并的单位，比如 std::string find(std::string x)，然后 union find 的初始化不一定要在外面，也可以在 bool unite(std::string a, std::string b) 里面做

#### original version

```cpp
class Solution {
private:
    std::vector<int> parent;
    std::vector<int> size;

    int find(int x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

    void backtrack(const std::vector<std::vector<std::string>>& options,
                   int startIndex,
                   std::vector<std::string>& res,
                   std::string& path) {
        // collect result
        if (startIndex == options.size()) {
            res.push_back(path.substr(0, path.size() - 1));
            return;
        }

        for (const auto& option : options[startIndex]) {
            // make decision
            auto originalSize = path.size();
            path.append(option).append(" ");

            backtrack(options, startIndex + 1, res, path);

            // cancel decision
            path.resize(originalSize);
        }
    }

public:
    vector<string> generateSentences(vector<vector<string>>& synonyms, string text) {
        // edge case
        if (text.empty()) {
            return {};
        }

        std::unordered_map<std::string, int> str2Num;
        std::unordered_map<int, std::string> num2Str;
        int num = 0;

        for (const auto& synonym : synonyms) {
            const auto& str1 = synonym.front();
            const auto& str2 = synonym.back();

            if (!str2Num.count(str1)) {
                str2Num[str1] = num;
                num2Str[num] = str1;
                ++num;
            }

            if (!str2Num.count(str2)) {
                str2Num[str2] = num;
                num2Str[num] = str2;
                ++num;
            }
        }

        // initialize union find
        parent.resize(num);
        size.assign(num, 1);
        for (int i = 0; i < num; ++i) {
            parent[i] = i;
        }

        for (const auto& synonym : synonyms) {
            const auto& str1 = synonym.front();
            const auto& str2 = synonym.back();

            unite(str2Num[str1], str2Num[str2]);
        }

        std::unordered_map<std::string, std::vector<std::string>> groups;
        for (const auto& [num, str] : num2Str) {
            auto rootStr = num2Str[find(num)];
            groups[rootStr].push_back(str);
        }

        std::vector<std::vector<std::string>> options;
        std::stringstream ss(text);
        std::string word;
        while (ss >> word) {
            if (str2Num.count(word)) {
                auto group = groups[num2Str[find(str2Num[word])]];
                std::sort(group.begin(), group.end());
                options.push_back(group);
            } else {
                options.push_back({word});
            }
        }

        std::vector<std::string> res;
        std::string path;

        backtrack(options, 0, res, path);

        return res;
    }
};
```

#### new version

```cpp
class Solution {
private:
    std::unordered_map<std::string, std::string> parent;
    std::unordered_map<std::string, int> size;

    std::string find(std::string x) {
        if (x == parent[x]) {
            return x;
        }

        auto root = find(parent[x]);
        parent[x] = root;
        return root;
    }

    bool unite(std::string a, std::string b) {
        if (!parent.count(a)) {
            parent[a] = a;
            size[a] = 1;
        }

        if (!parent.count(b)) {
            parent[b] = b;
            size[b] = 1;
        }

        auto rootA = find(a);
        auto rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] > size[rootB]) {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }

        return true;
    }

    void backtrack(const std::vector<std::vector<std::string>>& options,
                   int startIndex,
                   std::vector<std::string>& res,
                   std::string& path) {
        // collect result
        if (startIndex == options.size()) {
            res.push_back(path.substr(0, path.size() - 1));
            return;
        }

        for (const auto& option : options[startIndex]) {
            // make decision
            auto originalSize = path.size();
            path.append(option).append(" ");

            backtrack(options, startIndex + 1, res, path);

            // cancel decision
            path.resize(originalSize);
        }
    }

public:
    vector<string> generateSentences(vector<vector<string>>& synonyms, string text) {
        // edge case
        if (text.empty()) {
            return {};
        }

        for (const auto& synonym : synonyms) {
            const auto& str1 = synonym.front();
            const auto& str2 = synonym.back();

            unite(str1, str2);
        }

        std::unordered_map<std::string, std::vector<std::string>> groups;
        for (const auto& [str, parentStr] : parent) {
            auto rootStr = find(str);
            groups[rootStr].push_back(str);
        }

        std::vector<std::vector<std::string>> options;
        std::stringstream ss(text);
        std::string word;
        while (ss >> word) {
            if (parent.count(word)) {
                auto group = groups[find(word)];
                std::sort(group.begin(), group.end());
                options.push_back(group);
            } else {
                options.push_back({word});
            }
        }

        std::vector<std::string> res;
        std::string path;

        backtrack(options, 0, res, path);

        return res;
    }
};
```

### [207. Course Schedule](https://leetcode.com/problems/course-schedule/)

#### tag - 好题，第一次学习环检测和拓扑排序，可以用 dfs 和 bfs 两种方法来做；dfs 方法里需要先判断 onPath[cur] 再判断 visited[cur]；；bfs 方法里不需要 visited，原因是 We don't need a visited array because each node is enqueued only when its indegree becomes zero. Since indegrees only decrease, each node can be enqueued at most once.

#### dfs

```cpp
class Solution {
private:
    void dfs(const std::vector<std::vector<int>>& graph,
             std::vector<bool>& onPath,
             std::vector<bool>& visited,
             int cur,
             bool& canFinishAll) {
        if (!canFinishAll) {
            return;
        }

        if (onPath[cur]) {
            canFinishAll = false;
            return;
        }

        if (visited[cur]) {
            return;
        }

        onPath[cur] = true;
        visited[cur] = true;

        for (const auto neighbor : graph[cur]) {
            dfs(graph, onPath, visited, neighbor, canFinishAll);
        }

        onPath[cur] = false;
    }

public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // edge case
        if (numCourses < 0) {
            return false;
        }

        // build an adjacency list
        std::vector<std::vector<int>> graph(numCourses);
        for (const auto& prerequisite : prerequisites) {
            auto a = prerequisite.front();
            auto b = prerequisite.back();

            graph[b].push_back(a);
        }

        std::vector<bool> onPath(numCourses, false);
        std::vector<bool> visited(numCourses, false);
        bool canFinishAll = true;

        for (const auto& prerequisite : prerequisites) {
            dfs(graph, onPath, visited, prerequisite.back(), canFinishAll);
            if (!canFinishAll) {
                return canFinishAll;
            }
        }

        return canFinishAll;
    }
};

/*
Time Complexity: O(n + m), where n is numCourses, m is prerequisites.size()
Space Complexity: O(n + m)
*/
```

#### bfs

```cpp
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // edge case
        if (numCourses < 0) {
            return false;
        }

        // build an adjacency list
        std::vector<std::vector<int>> graph(numCourses);
        std::vector<int> indegree(numCourses, 0);

        for (const auto& prerequisite : prerequisites) {
            auto a = prerequisite.front();
            auto b = prerequisite.back();

            graph[b].push_back(a);
            ++indegree[a];
        }

        std::queue<int> q;
        for (int i = 0; i < numCourses; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        int count = 0;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            ++count;

            for (const auto neighbor : graph[cur]) {
                --indegree[neighbor];

                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        return count == numCourses;
    }
};

/*
Time Complexity: O(n + m), where n is numCourses, m is prerequisites.size()
Space Complexity: O(n + m)
*/
```

### [210. Course Schedule II](https://leetcode.com/problems/course-schedule-ii/)

#### tag - 好题，第一次学习环检测和拓扑排序，直接根据 207. Course Schedule 里的思路拓展一下就行

#### dfs

```cpp
class Solution {
private:
    void dfs(std::vector<std::vector<int>>& graph,
             std::vector<int>& res,
             std::vector<bool>& onPath,
             std::vector<bool>& visited,
             bool& canFinish,
             int cur) {
        if (!canFinish) {
            return;
        }

        if (onPath[cur]) {
            canFinish = false;
            return;
        }

        if (visited[cur]) {
            return;
        }

        onPath[cur] = true;
        visited[cur] = true;

        for (const auto neighbor : graph[cur]) {
            dfs(graph, res, onPath, visited, canFinish, neighbor);
        }

        onPath[cur] = false;

        res.push_back(cur);
    }

public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // edge case
        if (numCourses < 0) {
            return {};
        }

        // build an adjacency list
        std::vector<std::vector<int>> graph(numCourses);
        for (const auto& prerequisite : prerequisites) {
            auto a = prerequisite.front();
            auto b = prerequisite.back();

            graph[b].push_back(a);
        }

        std::vector<int> res;
        std::vector<bool> onPath(numCourses, false);
        std::vector<bool> visited(numCourses, false);
        bool canFinish = true;

        for (int i = 0; i < numCourses; ++i) {
            dfs(graph, res, onPath, visited, canFinish, i);
            if (!canFinish) {
                return {};
            }
        }

        std::reverse(res.begin(), res.end());

        return res;
    }
};

/*
Time Complexity: O(n + m), where n is numCourses, m is prerequisites.size()
Space Complexity: O(n + m)
*/
```

#### bfs

```cpp
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // edge case
        if (numCourses < 0) {
            return {};
        }

        // build an adjacency list
        std::vector<std::vector<int>> graph(numCourses);
        std::vector<int> indegree(numCourses, 0);

        for (const auto& prerequisite : prerequisites) {
            auto a = prerequisite.front();
            auto b = prerequisite.back();

            graph[b].push_back(a);
            ++indegree[a];
        }

        std::queue<int> q;
        for (int i = 0; i < numCourses; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        std::vector<int> res;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            res.push_back(cur);

            for (const auto neighbor : graph[cur]) {
                --indegree[neighbor];

                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        if (res.size() != numCourses) {
            return {};
        }

        return res;
    }
};

/*
Time Complexity: O(n + m), where n is numCourses, m is prerequisites.size()
Space Complexity: O(n + m)
*/
```

### [269. Alien Dictionary](https://leetcode.com/problems/alien-dictionary/)

#### tag - 这题难点是如何构建 graph，太复杂了，edge case 太多，需要注意下

```cpp
class Solution {
public:
    string alienOrder(vector<string>& words) {
        // edge case
        if (words.empty()) {
            return "";
        }

        // build an adjacency list
        std::vector<std::unordered_set<char>> graph(26);
        std::vector<int> indegree(26, 0);
        std::unordered_set<char> letters;

        for (const auto& word : words) {
            for (const auto ch : word) {
                letters.insert(ch);
            }
        }

        for (int i = 1; i < words.size(); ++i) {
            const auto& prev = words[i - 1];
            const auto& cur = words[i];

            int len = std::min(prev.size(), cur.size());
            int j = 0;

            while (j < len && prev[j] == cur[j]) {
                ++j;
            }

            if (j == len) {
                if (prev.size() > cur.size()) {
                    return "";
                }
                continue;
            }

            if (graph[prev[j] - 'a'].count(cur[j])) {
                continue;
            }

            graph[prev[j] - 'a'].insert(cur[j]);
            ++indegree[cur[j] - 'a'];
        }

        std::queue<char> q;
        for (const auto ch : letters) {
            if (indegree[ch - 'a'] == 0) {
                q.push(ch);
            }
        }

        std::string res;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            res.push_back(cur);

            for (const auto neighbor : graph[cur - 'a']) {
                --indegree[neighbor - 'a'];

                if (indegree[neighbor - 'a'] == 0) {
                    q.push(neighbor);
                }
            }
        }

        if (res.size() != letters.size()) {
            return "";
        }

        return res;
    }
};

/*
Time Complexity: O(l + n * m + l + E), where n is words.size(), m is average size of word, l is letters.size()
Space Complexity: O(l + E)
*/
```

### [1136. Parallel Courses](https://leetcode.com/problems/parallel-courses/)

#### tag - dfs 方法推荐掌握，感觉自己对 Top-down Dynamic Programming 的题目不是太熟悉，需要多加练习

#### Memoized DFS, Top-down Dynamic Programming

```cpp
class Solution {
private:
    void dfs(std::vector<std::vector<int>>& graph,
             std::vector<bool>& onPath,
             std::vector<int>& memo,
             bool& canFinish,
             int cur) {
        if (!canFinish) {
            return;
        }

        if (onPath[cur]) {
            canFinish = false;
            return;
        }

        if (memo[cur] != 1) {
            return;
        }

        onPath[cur] = true;

        for (const auto neighbor : graph[cur]) {
            dfs(graph, onPath, memo, canFinish, neighbor);
            memo[cur] = std::max(memo[cur], memo[neighbor] + 1);
        }

        onPath[cur] = false;
    }

public:
    int minimumSemesters(int n, vector<vector<int>>& relations) {
        // edge case
        if (n <= 0) {
            return -1;
        }

        // build an directed adjacency list
        std::vector<std::vector<int>> graph(n + 1);

        for (const auto& relation : relations) {
            const auto prevCourse = relation.front();
            const auto nextCourse = relation.back();

            graph[prevCourse].push_back(nextCourse);
        }

        int maxSteps = 0;
        std::vector<bool> onPath(n + 1, false);
        std::vector<int> memo(n + 1, 1);
        bool canFinish = true;

        for (int i = 1; i <= n; ++i) {
            dfs(graph, onPath, memo, canFinish, i);

            if (!canFinish) {
                return -1;
            }

            maxSteps = std::max(maxSteps, memo[i]);
        }

        return maxSteps;
    }
};
```

#### bfs

```cpp
class Solution {
public:
    int minimumSemesters(int n, vector<vector<int>>& relations) {
        // edge case
        if (n <= 0) {
            return -1;
        }

        // build an directed adjacency list
        std::vector<std::vector<int>> graph(n + 1);
        std::vector<int> indegree(n + 1, 0);

        for (const auto& relation : relations) {
            const auto prevCourse = relation.front();
            const auto nextCourse = relation.back();

            graph[prevCourse].push_back(nextCourse);
            ++indegree[nextCourse];
        }

        std::queue<int> q;
        for (int i = 1; i <= n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        int steps = 0;
        int count = 0;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto cur = q.front();
                q.pop();

                ++count;

                for (const auto neighbor : graph[cur]) {
                    --indegree[neighbor];

                    if (indegree[neighbor] == 0) {
                        q.push(neighbor);
                    }
                }
            }

            ++steps;
        }

        if (count != n) {
            return -1;
        }

        return steps;
    }
};
```

### [2050. Parallel Courses III](https://leetcode.com/problems/parallel-courses-iii/)

#### tag - 好题，Topological Sort (Kahn's Algorithm) + DP 的组合，需要多联系

```cpp
class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        // build a directed adjacency list
        std::vector<std::vector<int>> graph(n + 1);
        std::vector<int> indegree(n + 1, 0);
        // dp[i] represents minimum number of months needed to complete course i
        // dp[i] = std::max(dp[j], dp[k], ...) + time[i - 1]
        std::vector<int> dp(n + 1, 0);

        for (const auto& relation : relations) {
            const auto prevCourse = relation.front();
            const auto nextCourse = relation.back();

            graph[prevCourse].push_back(nextCourse);
            ++indegree[nextCourse];
        }

        std::queue<int> q;
        for (int i = 1; i <= n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
                dp[i] = time[i - 1];
            }
        }

        int minMonths = 0;
        int count = 0;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            ++count;
            minMonths = std::max(minMonths, dp[cur]);

            for (const auto neighbor : graph[cur]) {
                dp[neighbor] = std::max(dp[neighbor], dp[cur] + time[neighbor - 1]);

                --indegree[neighbor];
                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        if (count != n) {
            return -1;
        }

        return minMonths;
    }
};
```

### [875. Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/)

#### tag - 核心思想不是在数组中二分查找某个元素，而是在所有可能的答案中，二分查找满足条件的最小值。而且要非常注意二分查找的边界，比如 left < right 和 left <= right 的区别

```cpp
class Solution {
private:
    bool canFinish(const vector<int>& piles, int h, int k) {
        int totalHours = 0;

        for (const auto pile : piles) {
            int upperBoundHours = (pile + k - 1) / k;
            totalHours += upperBoundHours;
        }

        return totalHours <= h;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        // edge case
        if (piles.empty() || h <= 0) {
            return -1;
        }

        const int n = piles.size();
        
        int left = 1;
        int right = *std::max_element(piles.begin(), piles.end());

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (canFinish(piles, h, mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    }
};
```

### [1231. Divide Chocolate](https://leetcode.com/problems/divide-chocolate/)

#### tag - 这题的闭区间收敛和 875. Koko Eating Bananas 不一样，mid 要取上界，需要十分注意，并且处理时间复杂度的时候千万别忘了二分查找的对数性质。在 while (left < right) 的闭区间收敛模板中：保留左边界为 mid，中点就向右偏。保留右边界为 mid，中点就向左偏。以后写任何二分查找，只要不确定边界是否正确，就代入 left = 5, right = 6，检查两个分支是否都能缩小区间。这是非常实用的面试自检技巧。

```cpp
class Solution {
private:
    bool canDivide(const vector<int>& sweetness, int k, int totalSweet) {
        int curSum = 0;
        int pieces = 0;

        for (const auto sweet : sweetness) {
            curSum += sweet;
            if (curSum >= totalSweet) {
                curSum = 0;
                ++pieces;
            }
        }

        return pieces >= k + 1;
    }

public:
    int maximizeSweetness(vector<int>& sweetness, int k) {
        // edge case
        if (sweetness.empty() || k < 0) {
            return -1;
        }
        
        int sum = 0;
        for (const auto sweet : sweetness) {
            sum += sweet;
        }

        int left = *std::min_element(sweetness.begin(), sweetness.end());
        int right = sum / (k + 1);

        while (left < right) {
            int mid = left + (right - left + 1) / 2;

            if (canDivide(sweetness, k, mid)) {
                left = mid;
            } else {
                right = mid - 1;
            }
        }

        return left;
    }
};

/*
Time Complexity: O(n + log(right - left) * n), where n is sweetness.size()
Space Complexity: O(1)
*/
```

### [2115. Find All Possible Recipes from Given Supplies](https://leetcode.com/problems/find-all-possible-recipes-from-given-supplies/)

#### tag - 如何区分出这是一道拓扑排序的题很重要。另外，构建图的时候方向不要搞混了，是 ingredient -> recipe，而不是 recipe -> ingredient

```cpp
class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        // edge case
        if (recipes.empty() || ingredients.empty() || supplies.empty()) {
            return {};
        }

        const int n = recipes.size();

        // build a directed adjacency list
        std::unordered_map<std::string, std::unordered_set<std::string>> graph;
        std::unordered_map<std::string, int> indegree;

        for (int i = 0; i < n; ++i) {
            const auto& recipe = recipes[i];
            const auto& ingredientsVec = ingredients[i];

            for (const auto& ingredient : ingredientsVec) {
                graph[ingredient].insert(recipe);
                ++indegree[recipe];
            }
        }

        std::queue<std::string> q;
        for (const auto& supply : supplies) {
            q.push(supply);
        }

        std::vector<std::string> res;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            for (const auto& neighbor : graph[cur]) {
                --indegree[neighbor];

                if (indegree[neighbor] == 0) {
                    res.push_back(neighbor);
                    q.push(neighbor);
                }
            }
        }

        return res;
    }
};

/*
Input: recipes = ["bread","sandwich"], ingredients = [["yeast","flour"],["bread","meat"]], supplies = ["yeast","flour","meat"]

yeast -> bread
flour -> bread

bread -> sandwich
meat -> sandwich

Time Complexity: O(V + E), where V is recipes.size() + supplies.size(), E is total number of dependencies
Space Complexity: O(V + E)
*/
```

### [444. Sequence Reconstruction](https://leetcode.com/problems/sequence-reconstruction/)

#### tag - 好题，这道题可以通过判断每层的 size 是否等于 1 来做。

```cpp
class Solution {
public:
    bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences) {
        // edge case
        if (nums.empty() || sequences.empty()) {
            return false;
        }

        const int n = nums.size();

        // build a directed adjacency list
        std::vector<std::unordered_set<int>> graph(n + 1);
        std::vector<int> indegree(n + 1);

        for (const auto& sequence : sequences) {
            if (sequence.size() <= 1) {
                continue;
            }

            for (int i = 1; i < sequence.size(); ++i) {
                auto prev = sequence[i - 1];
                auto cur = sequence[i];

                if (graph[prev].count(cur)) {
                    continue;
                }

                graph[prev].insert(cur);
                ++indegree[cur];
            }
        }

        std::queue<int> q;
        for (int i = 1; i <= n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        int i = 0;

        while (!q.empty()) {
            auto size = q.size();

            if (size != 1) {
                return false;
            }

            while (size--) {
                auto cur = q.front();
                q.pop();

                if (cur != nums[i++]) {
                    return false;
                }

                for (const auto neighbor : graph[cur]) {
                    --indegree[neighbor];

                    if (indegree[neighbor] == 0) {
                        q.push(neighbor);
                    }
                }
            }
        }

        return i == n;
    }
};

/*
Time Complexity: O(V + L + E), where V is n, L is sequences.size(), E is total number of dependencies
Space Complexity: O(V + E)

Input: nums = [1,2,3], sequences = [[1,2],[1,3]]
1 -> 2
1 -> 3

so there are two possible supersequences: [1,2,3] and [1,3,2]

find a shortest possible supersequence that has only one topological sorting and is shortest
*/
```

### [843. Guess the Word](https://leetcode.com/problems/guess-the-word/)

#### tag - 好题，思路很新奇，第一次遇到 minimax 的题目，建议直接背思路

```cpp
/**
 * // This is the Master's API interface.
 * // You should not implement it, or speculate about its implementation
 * class Master {
 *   public:
 *     int guess(string word);
 * };
 */
class Solution {
private:
    int match(const std::string& a, const std::string& b) {
        if (a.size() != b.size()) {
            return 0;
        }

        int count = 0;

        for (int i = 0; i < 6; ++i) {
            if (a[i] == b[i]) {
                ++count;
            }
        }

        return count;
    }

    std::string getBestPivot(const std::vector<std::string>& candidates) {
        std::string bestPivot;
        int minMatches = INT_MAX;

        for (const auto& pivot : candidates) {
            std::vector<int> buckets(7, 0);

            for (const auto& word : candidates) {
                int matches = match(pivot, word);
                ++buckets[matches];
            }

            int maxMatchesOfThisCandidate = *std::max_element(buckets.begin(), buckets.end());

            if (maxMatchesOfThisCandidate < minMatches) {
                bestPivot = pivot;
                minMatches = maxMatchesOfThisCandidate;
            }
        }

        return bestPivot;
    }

public:
    void findSecretWord(vector<string>& words, Master& master) {
        // edge case
        if (words.empty()) {
            return;
        }

        std::vector<std::string> candidates = words;

        while (!candidates.empty()) {
            auto pivot = getBestPivot(candidates);

            int matches = master.guess(pivot);
            if (matches == 6) {
                return;
            }

            std::vector<std::string> newCandidates;

            for (const auto& word : candidates) {
                if (match(word, pivot) == matches) {
                    newCandidates.push_back(word);
                }
            }

            candidates = std::move(newCandidates);
        }
    }
};
```

### [1002. Find Common Characters](https://leetcode.com/problems/find-common-characters/)

#### tag - 好题，思路很新奇，我很喜欢

```cpp
class Solution {
public:
    vector<string> commonChars(vector<string>& words) {
        // edge case
        if (words.empty()) {
            return {};
        }

        std::vector<int> minFreq(26, INT_MAX);

        for (const auto& word : words) {
            std::vector<int> freq(26, 0);

            for (const auto ch : word) {
                ++freq[ch - 'a'];
            }

            for (int i = 0; i < 26; ++i) {
                minFreq[i] = std::min(minFreq[i], freq[i]);
            }
        }
        
        std::vector<std::string> res;

        for (int i = 0; i < 26; ++i) {
            int count = minFreq[i];
            while (count--) {
                res.push_back(std::string(1, 'a' + i));
            }
        }

        return res;
    }
};

/*
Time Complexity: O(n * m), where n is words.size(), m is the average size of word
Space Complexity: O(1)

"bella"
b: 1
e: 1
l: 2
a: 1

"label"
b: 1
e: 1
l: 2
a: 1

"roller"
b: 0
e: 1
l: 2
a: 0
r: 2
o: 1
*/
```

### [1170. Compare Strings by Frequency of the Smallest Character](https://leetcode.com/problems/compare-strings-by-frequency-of-the-smallest-character/)

#### tag - 学习了如何使用 std::upper_bound 以及如何手写 binary search

#### std::upper_bound

```cpp
class Solution {
private:
    int getFrequency(const std::string& s) {
        if (s.empty()) {
            return 0;
        }

        char minCh = s[0];
        int freq = 0;

        for (const auto ch : s) {
            if (ch < minCh) {
                minCh = ch;
                freq = 1;
            } else if (ch == minCh) {
                ++freq;
            }
        }

        return freq;
    }

public:
    vector<int> numSmallerByFrequency(vector<string>& queries, vector<string>& words) {
        // edge case
        if (queries.empty() || words.empty()) {
            return {};
        }

        const int n = words.size();

        std::vector<int> wordsFreq(n);
        for (int i = 0; i < n; ++i) {
            wordsFreq[i] = getFrequency(words[i]);
        }

        std::sort(wordsFreq.begin(), wordsFreq.end());

        std::vector<int> res;

        for (const auto& query : queries) {
            int freq = getFrequency(query);

            auto it = std::upper_bound(wordsFreq.begin(), wordsFreq.end(), freq);

            res.push_back(wordsFreq.end() - it);
        }

        return res;
    }
};
```

#### binary search

```cpp
class Solution {
private:
    int getFrequency(const std::string& s) {
        if (s.empty()) {
            return 0;
        }

        char minCh = s[0];
        int freq = 0;

        for (const auto ch : s) {
            if (ch < minCh) {
                minCh = ch;
                freq = 1;
            } else if (ch == minCh) {
                ++freq;
            }
        }

        return freq;
    }

public:
    vector<int> numSmallerByFrequency(vector<string>& queries, vector<string>& words) {
        // edge case
        if (queries.empty() || words.empty()) {
            return {};
        }

        const int n = words.size();

        std::vector<int> wordsFreq(n);
        for (int i = 0; i < n; ++i) {
            wordsFreq[i] = getFrequency(words[i]);
        }

        std::sort(wordsFreq.begin(), wordsFreq.end());

        std::vector<int> res;

        for (const auto& query : queries) {
            int freq = getFrequency(query);

            int left = 0;
            int right = wordsFreq.size();

            while (left < right) {
                int mid = left + (right - left) / 2;

                if (freq >= wordsFreq[mid]) {
                    left = mid + 1;
                } else {
                    right = mid;
                }
            }

            res.push_back(wordsFreq.size() - left);
        }

        return res;
    }
};
```

### [560. Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/)

#### tag - 好题，prefix + hashmap 需要掌握

#### brute force

```cpp
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();
        int count = 0;

        for (int i = 0; i < n; ++i) {
            int sum = 0;

            for (int j = i; j < n; ++j) {
                sum += nums[j];
                if (sum == k) {
                    ++count;
                }
            }
        }

        return count;
    }
};

/*
Time Complexity: O(n * n)
Space Complexity: O(1)
*/
```

#### prefix + hashmap

```cpp
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        std::unordered_map<int, int> prefix2Count;
        prefix2Count[0] = 1;
        
        int preSum = 0;
        int res = 0;

        for (const auto num : nums) {
            preSum += num;
            auto target = preSum - k;

            res += prefix2Count[target];

            ++prefix2Count[preSum];
        }

        return res;
    }
};

/*
Time Complexity: O(n), where n is nums.size()
Space Complexity: O(n)

prefix[i] represents the prefix sum of the first i elements in num
prefix[right + 1] - prefix[left] = k
prefix[left] = prefix[right + 1] - k

nums = [1,1,1], k = 2
1th loop: preSum = 1, target = -1, prefix2Count = {{0, 1}, {-1, 0}, {1, 1}}, res = 0
2nd loop: preSum = 2, target = 0, prefix2Count = {{0, 1}, {-1, 0}, {1, 1}, {2, 1}}, res = 1
3rd loop: preSum = 3, target = 1, prefix2Count = {{0, 1}, {-1, 0}, {1, 1}, {2, 1}, {3, 1}}, res = 2
*/
```

### [212. Word Search II](https://leetcode.com/problems/word-search-ii/)

#### tag - 第一次接触 trie，还需要多加练习

#### TLE

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1},
    };

    void backtrack(std::vector<std::vector<char>>& board, 
                   const std::string& word,
                   int i,
                   int j,
                   int startIndex,
                   bool& isFound) {
        // collect result
        if (startIndex == word.size() - 1) {
            isFound = true;
            return;
        }

        const int m = board.size();
        const int n = board[0].size();

        for (const auto& [dx, dy] : directions) {
            int x = i + dx;
            int y = j + dy;

            if (x < 0 || x >= m || 
                y < 0 || y >= n) {
                continue;
            }

            if (board[x][y] != word[startIndex + 1]) {
                continue;
            }

            // make a decision
            auto originalChar = board[x][y];
            board[x][y] = '#';

            backtrack(board, word, x, y, startIndex + 1, isFound);

            // cancel decision
            board[x][y] = originalChar;

            if (isFound) {
                break;
            }
        }
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        // edge case
        if (board.empty() || board[0].empty() || words.empty()) {
            return {};
        }

        const int m = board.size();
        const int n = board[0].size();

        std::unordered_set<std::string> res;

        for (const auto& word : words) {
            if (word.empty()) {
                continue;
            }

            bool isFound = false;

            for (int i = 0; i < m && !isFound; ++i) {
                for (int j = 0; j < n && !isFound; ++j) {
                    if (board[i][j] != word[0]) {
                        continue;
                    }

                    // make a decision
                    auto originalChar = board[i][j];
                    board[i][j] = '#';

                    backtrack(board, word, i, j, 0, isFound);

                    // cancel decision
                    board[i][j] = originalChar;

                    if (isFound) {
                        res.insert(word);
                    }
                }
            }
        }

        return std::vector(res.begin(), res.end());
    }
};
```

#### Trie

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1},
    };

    struct TrieNode {
        std::vector<TrieNode*> children = std::vector<TrieNode*>(26, nullptr);
        std::string word;
    };
    
    TrieNode* root;

    void insert(const std::string& word) {
        auto node = root;

        for (const auto ch : word) {
            int index = ch - 'a';

            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->word = word;
    }

    void backtrack(std::vector<std::vector<char>>& board,
                   TrieNode* parent,
                   int i, int j,
                   std::unordered_set<std::string>& res) {
        // base case
        const int m = board.size();
        const int n = board[0].size();

        if (i < 0 || i >= m || 
            j < 0 || j >= n) {
            return;
        }

        auto ch = board[i][j];
        if (ch == '#') {
            return;
        }

        auto index = ch - 'a';

        auto node = parent->children[index];
        if (!node) {
            return;
        }

        if (!node->word.empty()) {
            res.insert(node->word);
        }

        // make a decision
        board[i][j] = '#';

        for (const auto& [dx, dy] : directions) {
            int x = i + dx;
            int y = j + dy;

            if (x < 0 || x >= m || 
                y < 0 || y >= n) {
                continue;
            }

            if (board[x][y] == '#') {
                continue;
            }

            backtrack(board, node, x, y, res);
        }

        // cancel decision
        board[i][j] = ch;
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        // edge case
        if (board.empty() || board[0].empty() || words.empty()) {
            return {};
        }

        root = new TrieNode();

        for (const auto& word : words) {
            insert(word);
        }

        std::unordered_set<std::string> res;
        const int m = board.size();
        const int n = board[0].size();

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                backtrack(board, root, i, j, res);
            }
        }

        return std::vector<std::string>(res.begin(), res.end());
    }
};
```

### [227. Basic Calculator II](https://leetcode.com/problems/basic-calculator-ii/)

#### tag - 很难理解，需要多做

#### stack

```cpp
class Solution {
public:
    int calculate(string s) {
        // edge case
        if (s.empty()) {
            return 0;
        }

        const int n = s.size();

        std::stack<int> stk;
        int res = 0;
        int num = 0;
        char prevOp = '+';

        for (int i = 0; i < n; ++i) {
            auto ch = s[i];

            if (std::isdigit(ch)) {
                num = num * 10 + (ch - '0');
            }

            if ((!std::isdigit(ch) && ch != ' ') || i == n - 1) {
                if (prevOp == '+') {
                    stk.push(num);
                } else if (prevOp == '-') {
                    stk.push(-num);
                } else if (prevOp == '*') {
                    auto prev = stk.top();
                    stk.pop();
                    stk.push(prev * num);
                } else if (prevOp == '/') {
                    auto prev = stk.top();
                    stk.pop();
                    stk.push(prev / num);
                }

                prevOp = ch;
                num = 0;
            }
        }

        while (!stk.empty()) {
            res += stk.top();
            stk.pop();
        }

        return res;
    }
};
```

#### 直接用两个数存

```cpp
class Solution {
public:
    int calculate(string s) {
        // edge case
        if (s.empty()) {
            return 0;
        }

        const int n = s.size();

        int res = 0;
        int last = 0;
        int num = 0;
        char prevOp = '+';

        for (int i = 0; i < n; ++i) {
            const auto ch = s[i];

            if (std::isdigit(ch)) {
                num = num * 10 + (ch - '0');
            }
            
            if ((!std::isdigit(ch) && ch != ' ') || i == (n - 1)) {
                if (prevOp == '+') {
                    res += last;
                    last = num;
                } else if (prevOp == '-') {
                    res += last;
                    last = -num;
                } else if (prevOp == '*') {
                    last *= num;
                } else if (prevOp == '/') {
                    last /= num;
                }

                prevOp = ch;
                num = 0;
            }
        }

        return res += last;
    }
};
```

### [787. Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/)

#### tag - 好题，第一次接触 Bellman-Ford，需要多做。一句话记忆：读旧数组，写新数组，保证每一轮最多扩展一条边。

```cpp
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        std::vector<int> dist(n, INT_MAX);
        dist[src] = 0;

        for (int i = 0; i <= k; ++i) {
            auto next = dist;

            for (const auto& flight : flights) {
                const auto from = flight[0];
                const auto to = flight[1];
                const auto price = flight[2];

                if (dist[from] == INT_MAX) {
                    continue;
                }

                next[to] = std::min(next[to], dist[from] + price);
            }

            dist = std::move(next);
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};

/*
Time Complexity: O(k * (n + m)), where m is flights.size()
Space Complexity: O(n)
*/
```

### [329. Longest Increasing Path in a Matrix](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/)

#### tag - dfs + memorization, 思路很巧妙，我很喜欢这道题。memo[i][j] represents the longest increasing path starting from [i, j], including [i, j] itself

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1},
    };

    void dfs(const vector<vector<int>>& matrix,
             std::vector<std::vector<int>>& memo,
             int i, int j,
             int& res) {
        if (memo[i][j] != 0) {
            return;
        }

        memo[i][j] = 1;
        
        const int m = matrix.size();
        const int n = matrix[0].size();

        for (const auto& [dx, dy] : directions) {
            int x = i + dx;
            int y = j + dy;

            if (x < 0 || x >= m ||
                y < 0 || y >= n) {
                continue;
            }

            if (matrix[x][y] <= matrix[i][j]) {
                continue;
            }

            dfs(matrix, memo, x, y, res);

            memo[i][j] = std::max(memo[i][j], 1 + memo[x][y]);
        }

        res = std::max(res, memo[i][j]);
    }

public:
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        // edge case
        if (matrix.empty() || matrix[0].empty()) {
            return 0;
        }

        const int m = matrix.size();
        const int n = matrix[0].size();

        // memo[i][j] represents the longest increasing path starting from [i, j], including [i, j] itself
        std::vector<std::vector<int>> memo(m, std::vector<int>(n, 0));
        int res = 0;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                dfs(matrix, memo, i, j, res);
            }
        }

        return res;
    }
};

/*
Time Complexity: O(m * n)
Space Complexity: O(m * n)
*/
```

### [528. Random Pick with Weight](https://leetcode.com/problems/random-pick-with-weight/)

#### tag - 好题，思路很新奇，然后如何使用 std::upper_bound 和 std::lower_bound 也要学习下。因为 STL 没有直接提供寻找最后一个小于等于 target 的函数，所以我们先找到第一个大于 target 的元素，再向左移动一位。

```cpp
class Solution {
private:
    std::vector<int> prefix;

public:
    Solution(vector<int>& w) {
        const int n = w.size();

        // prefix[i] means the prefix sum of the first i elements
        prefix.assign(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + w[i];
        }
    }
    
    int pickIndex() {
        auto totalSum = prefix.back();

        int randNum = rand() % totalSum;

        // find the last element <= randNum
        auto it = std::upper_bound(prefix.begin(), prefix.end(), randNum) - 1;

        return it - prefix.begin();
    }
};

/*
Time Complexity: Solution: O(n), pickIndex: O(log(n))
Space Complexity: O(n)

w = [2, 1, 3]
prefix = [0, 2, 3, 6]
[0, 2), [2, 3), [3, 6)

randNum = 3
lower_bound: 2
upper_bound: 3
upper_bound - 1: 2

randNum = 4
lower_bound: 3
upper_bound: 3
upper_bound - 1: 2
*/

/**
 * Your Solution object will be instantiated and called as such:
 * Solution* obj = new Solution(w);
 * int param_1 = obj->pickIndex();
 */
```

### [1976. Number of Ways to Arrive at Destination](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/)

#### tag - 好题，思路需要自己画图理解。更短则覆盖，相等则累加，更长则忽略。

```cpp
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        // edge case
        if (n <= 0) {
            return -1;
        }

        using T = std::pair<int, long long>;

        // build an undirected adjacency list
        std::vector<std::vector<T>> graph(n);
        for (const auto& road : roads) {
            const auto u = road[0];
            const auto v = road[1];
            const auto time = road[2];

            graph[u].push_back({v, time});
            graph[v].push_back({u, time});
        }

        std::vector<long long> times(n, LLONG_MAX);
        times[0] = 0;

        std::vector<long long> ways(n, 0);
        ways[0] = 1;

        // min heap
        auto cmp = [](const T& a, const T& b) {
            return a.second > b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq(cmp);
        pq.push({0, 0});
        
        while (!pq.empty()) {
            auto [cur, curTime] = pq.top();
            pq.pop();

            if (curTime > times[cur]) {
                continue;
            }

            if (cur == n - 1) {
                break;
            }

            for (const auto& [neighbor, neighborTime] : graph[cur]) {
                auto newTime = curTime + neighborTime;
                if (newTime < times[neighbor]) {
                    times[neighbor] = newTime;
                    ways[neighbor] = ways[cur];

                    pq.push({neighbor, newTime});
                } else if (newTime == times[neighbor]) {
                    ways[neighbor] += ways[cur];
                    ways[neighbor] %= (int)(1e9 + 7);
                }
            }
        }

        return ways[n - 1];
    }
};

/*
Time Complexity: O(V + E + E * log(E))
Space Complexity: O(V + E)
*/
```

### [740. Delete and Earn](https://leetcode.com/problems/delete-and-earn/)

#### tag - 好题，思路很新奇，能转换成打家劫舍问题

```cpp
class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int maxNum = *std::max_element(nums.begin(), nums.end());

        std::vector<int> points(maxNum + 1, 0);
        for (const auto num : nums) {
            points[num] += num;
        }

        const int n = points.size();

        std::vector<int> dp(n + 1, 0);
        dp[1] = points[0];

        for (int i = 2; i <= n; ++i) {
            dp[i] = std::max(dp[i - 1], dp[i - 2] + points[i - 1]);
        }

        return dp[n];
    }
};
```

### [759. Employee Free Time](https://leetcode.com/problems/employee-free-time/)

#### tag - 还是基础的 sweep line 题目，K-way Merge + Min Heap 思路挺清晰，但代码太麻烦

#### sweep line

```cpp
/*
// Definition for an Interval.
class Interval {
public:
    int start;
    int end;

    Interval() {}

    Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        // edge case
        if (schedule.empty()) {
            return {};
        }

        using T = std::pair<int, int>;

        std::vector<T> events;
        for (const auto& person : schedule) {
            for (const auto& meeting : person) {
                events.push_back({meeting.start, 1});
                events.push_back({meeting.end, -1});
            }
        }

        std::sort(events.begin(), 
                  events.end(), 
                  [](const T& a, const T& b) {
            if (a.first == b.first) {
                return a.second < b.second; // make sure -1 is before 1
            }

            return a.first < b.first;
        });

        std::vector<Interval> res;
        int activeMeeting = 0;
        int prevActiveMeeting = -1;
        int start = 0;
        int end = 0;

        for (const auto& [time, delta] : events) {
            activeMeeting += delta;

            if (delta == 1) {
                start = time;
            } else if (delta == -1) {
                end = time;
            }

            if (prevActiveMeeting == 0 && activeMeeting == 1 && end < start) {
                res.push_back({end, start});
            }

            prevActiveMeeting = activeMeeting;
        }

        return res;
    }
};
```

#### Sorting + Merge Intervals

```cpp
/*
// Definition for an Interval.
class Interval {
public:
    int start;
    int end;

    Interval() {}

    Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        // edge case
        if (schedule.empty()) {
            return {};
        }

        std::vector<Interval> meetings;

        for (const auto& person : schedule) {
            for (const auto& meeting : person) {
                meetings.push_back(meeting);
            }
        }

        if (meetings.empty()) {
            return {};
        }

        std::sort(meetings.begin(), 
                  meetings.end(), 
                  [](const auto& a, const auto& b) {
            return a.start < b.start;
        });

        const int n = meetings.size();
        int end = meetings[0].end;
        std::vector<Interval> res;

        for (const auto& meeting : meetings) {
            if (meeting.start > end) {
                res.push_back({end, meeting.start});
            }

            end = std::max(end, meeting.end);
        }

        return res;
    }
};
```

#### K-way Merge + Min Heap

```cpp
class Solution {
private:
    struct Node {
        int start;
        int end;
        int employeeIndex;
        int intervalIndex;
    };

public:
    vector<Interval> employeeFreeTime(
        vector<vector<Interval>> schedule) {

        // Edge case
        if (schedule.empty()) {
            return {};
        }

        // Min heap sorted by start time
        auto cmp = [](const Node& a, const Node& b) {
            return a.start > b.start;
        };

        std::priority_queue<Node,
                            std::vector<Node>,
                            decltype(cmp)> pq(cmp);

        const int k = schedule.size();

        // Push the first interval of each employee
        for (int i = 0; i < k; ++i) {
            if (!schedule[i].empty()) {
                const auto& interval = schedule[i][0];

                pq.push({
                    interval.start,
                    interval.end,
                    i,
                    0
                });
            }
        }

        if (pq.empty()) {
            return {};
        }

        std::vector<Interval> res;
        int end = pq.top().end;

        while (!pq.empty()) {
            auto cur = pq.top();
            pq.pop();

            // Find a free interval
            if (cur.start > end) {
                res.emplace_back(end, cur.start);
            }

            // Update the maximum end time
            end = std::max(end, cur.end);

            // Push the next interval of the same employee
            const int i = cur.employeeIndex;
            const int j = cur.intervalIndex + 1;

            if (j < schedule[i].size()) {
                const auto& next = schedule[i][j];

                pq.push({
                    next.start,
                    next.end,
                    i,
                    j
                });
            }
        }

        return res;
    }
};
```

### [1110. Delete Nodes And Return Forest](https://leetcode.com/problems/delete-nodes-and-return-forest/)

#### tag - Postorder DFS，要修改原始指针，需要设置参数为 TreeNode*& root

```cpp
class Solution {
private:
    void delNodes(TreeNode*& root,
                  const std::unordered_set<int>& deleteNodes,
                  std::vector<TreeNode*>& res) {
        // base case
        if (!root) {
            return;
        }

        delNodes(root->left, deleteNodes, res);
        delNodes(root->right, deleteNodes, res);

        if (deleteNodes.count(root->val)) {
            if (root->left) {
                res.push_back(root->left);
            }

            if (root->right) {
                res.push_back(root->right);
            }

            root = nullptr;
        }
    }

public:
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        // edge case
        if (!root) {
            return {};
        }

        if (to_delete.empty()) {
            return {root};
        }

        std::unordered_set<int> deleteNodes(to_delete.begin(), to_delete.end());

        std::vector<TreeNode*> res;

        delNodes(root, deleteNodes, res);

        if (root) {
            res.push_back(root);
        }

        return res;
    }
};
```

### [2096. Step-By-Step Directions From a Binary Tree Node to Another](https://leetcode.com/problems/step-by-step-directions-from-a-binary-tree-node-to-another/)

#### tag - LCA + DFS + Backtracking，非常好的综合题，我很喜欢，很适合在考前复习树的各种知识。第二种方法没有求解 LCA，而是直接从 root 出发，分别找到两个节点的路径，然后去掉最长公共前缀，非常新奇的解法，也很好

#### LCA + DFS + Backtracking

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    TreeNode* findLowestCommonAncestor(TreeNode* root, int startValue, int destValue) {
        // base case
        if (!root || root->val == startValue || root->val == destValue) {
            return root;
        }

        auto left = findLowestCommonAncestor(root->left, startValue, destValue);
        auto right = findLowestCommonAncestor(root->right, startValue, destValue);

        if (left && right) {
            return root;
        }

        return left ? left : right;
    }

    void backtrack(TreeNode* root, int dest, std::string& path, std::string& res) {
        // base case
        if (!root) {
            return;
        }

        // collect result
        if (root->val == dest) {
            res = path;
            return;
        }
        
        if (root->left) {
            // make a decision
            path.push_back('L');

            backtrack(root->left, dest, path, res);
            if (!res.empty()) {
                return;
            }

            // cancel decision
            path.pop_back();
        }

        if (root->right) {
            // make a decision
            path.push_back('R');

            backtrack(root->right, dest, path, res);
            if (!res.empty()) {
                return;
            }

            // cancel decision
            path.pop_back();
        }
    }

public:
    string getDirections(TreeNode* root, int startValue, int destValue) {
        // edge case
        if (!root) {
            return "";
        }

        auto lca = findLowestCommonAncestor(root, startValue, destValue);
        if (!lca) {
            return "";
        }

        std::string rightStr;
        std::string rightPath;
        backtrack(lca, startValue, rightPath, rightStr);
        rightStr.assign(rightStr.size(), 'U');

        std::string leftStr;
        std::string leftPath;
        backtrack(lca, destValue, leftPath, leftStr);

        return rightStr + leftStr;
    }
};

/*
Time Complexity: O(n), where n is the size of nodes, h is the height of the tree, k is (rightStr + leftStr).size()
Space Complexity: O(h + k)

1. find the lowest common ancestor by using postorder traversal
2. find the way from root to startValue and destValue
3. make the way of root to startValue to all 'U'
*/
```

#### DFS + Backtracking

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    void backtrack(TreeNode* root, int dest, std::string& path, std::string& res) {
        // base case
        if (!root) {
            return;
        }

        // collect result
        if (root->val == dest) {
            res = path;
            return;
        }

        
        if (root->left) {
            // make a decision
            path.push_back('L');

            backtrack(root->left, dest, path, res);
            if (!res.empty()) {
                return;
            }

            // cancel decision
            path.pop_back();
        }

        if (root->right) {
            // make a decision
            path.push_back('R');

            backtrack(root->right, dest, path, res);
            if (!res.empty()) {
                return;
            }

            // cancel decision
            path.pop_back();
        }
    }

public:
    string getDirections(TreeNode* root, int startValue, int destValue) {
        // edge case
        if (!root) {
            return "";
        }

        std::string rightStr;
        std::string rightPath;
        backtrack(root, startValue, rightPath, rightStr);

        std::string leftStr;
        std::string leftPath;
        backtrack(root, destValue, leftPath, leftStr);

        int i = 0;
        while (i < rightStr.size() && i < leftStr.size() && rightStr[i] == leftStr[i]) {
            ++i;
        }

        return std::string(rightStr.size() - i, 'U') + leftStr.substr(i);
    }
};

/*
Time Complexity: O(n), where n is the size of nodes, h is the height of the tree, k is (rightStr + leftStr).size()
Space Complexity: O(h + k)

1. find the lowest common ancestor by using postorder traversal
2. find the way from root to startValue and destValue
3. make the way of root to startValue to all 'U'
*/
```

### [239. Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/)

#### tag - 好题，第一次接触单调队列，很好的思想，注意 dq 里存的是 index 而不是 num，因为单调队列不仅需要知道谁最大，还需要知道谁已经滑出了窗口。记住以下四步：Pop front：移除过期元素。Pop back：维护单调递减性。Push back：加入当前元素。Collect result：获取窗口最大值。

```cpp
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return {};
        }

        const int n = nums.size();

        std::deque<int> dq;
        std::vector<int> res;

        for (int i = 0; i < n; ++i) {
            // remove the expired element
            if (!dq.empty() && dq.front() + k <= i) {
                dq.pop_front();
            }

            // maintaining decreasing order
            while (!dq.empty() && nums[i] > nums[dq.back()]) {
                dq.pop_back();
            }

            // add the newest element
            dq.push_back(i);

            // collect result
            if (i >= k - 1) {
                res.push_back(nums[dq.front()]);
            }
        }

        return res;
    }
};

/*
decreasing order in monotonic queue

*/
```

### [1438. Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/)

#### tag - 好题，能同时练习到滑动窗口和单调队列

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();

        std::deque<int> maxDq;
        std::deque<int> minDq;

        int res = 0;

        // [left, right)
        int left = 0;
        int right = 0;

        while (right < n) {
            auto rightNum = nums[right++];

            while (!maxDq.empty() && rightNum > nums[maxDq.back()]) {
                maxDq.pop_back();
            }
            maxDq.push_back(right - 1);
            auto maxNum = nums[maxDq.front()];

            while (!minDq.empty() && rightNum < nums[minDq.back()]) {
                minDq.pop_back();
            }
            minDq.push_back(right - 1);
            auto minNum = nums[minDq.front()];

            while (maxNum - minNum > limit) {
                auto leftNum = nums[left++];

                if (!maxDq.empty() && maxDq.front() < left) {
                    maxDq.pop_front();
                }
                maxNum = nums[maxDq.front()];

                if (!minDq.empty() && minDq.front() < left) {
                    minDq.pop_front();
                }
                minNum = nums[minDq.front()];
            }

            res = std::max(res, right - left);
        }

        return res;
    }
};
```

### [1696. Jump Game VI](https://leetcode.com/problems/jump-game-vi/)

#### tag - 好题，能同时练习到 dp 以及单调队列，注意这里维护的是 dp 的单调性，而不是 nums 的，也不要忘了 dq.push_back(1); 的初始化，建议 dq 里直接存 dp 1-indexed 的下标，而不是 nums 的下标，可以多练习这道题

```cpp
class Solution {
public:
    int maxResult(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return INT_MIN;
        } 

        const int n = nums.size();

        // define dp table
        std::vector<int> dp(n + 1, INT_MIN);
        // initialize dp table
        dp[1] = nums[0];

        std::deque<int> dq;
        dq.push_back(1);

        for (int j = 2; j <= n; ++j) {
            // remove outdated indices
            if (!dq.empty() && dq.front() < j - k) {
                dq.pop_front();
            }

            // state transition
            dp[j] = dp[dq.front()] + nums[j - 1];

            // maintain monotonically decreasing order
            while (!dq.empty() && dp[j] > dp[dq.back()]) {
                dq.pop_back();
            }

            dq.push_back(j);
        }

        return dp[n];
    }
};

/*
dp[j] represents the maximum score we can achieve when reaching index j - 1.

dp state transition:
dp[j] = max(dp[i]) + nums[j - 1],
where i ranges from max(j - k, 1) to j - 1.

the monotonic deque stores dp indices in decreasing order of their corresponding dp values
*/
```

### [1425. Constrained Subsequence Sum](https://leetcode.com/problems/constrained-subsequence-sum/)

#### tag - 和上一题几乎一样，只不过 dp 状态转移公式不同

```cpp
class Solution {
public:
    int constrainedSubsetSum(vector<int>& nums, int k) {
        // edge cases
        if (nums.empty() || k <= 0) {
            return INT_MIN;
        }

        const int n = nums.size();

        // define dp table
        std::vector<int> dp(n + 1, INT_MIN);

        // initialize dp table
        dp[1] = nums[0];

        std::deque<int> dq;
        dq.push_back(1);

        int res = dp[1];

        for (int j = 2; j <= n; ++j) {
            // remove expired index
            while (!dq.empty() && dq.front() < j - k) {
                dq.pop_front();
            }

            dp[j] = std::max(nums[j - 1], dp[dq.front()] + nums[j - 1]);
            res = std::max(res, dp[j]);

            // maintain monotonic decreasing order
            while (!dq.empty() && dp[j] > dp[dq.back()]) {
                dq.pop_back();
            }

            dq.push_back(j);
        }

        return res;
    }
};

/*
dp[j] represents the maximum sum of a non-empty subsequence reaches nums[j - 1]

dp state transition:
dp[j] = std::max(nums[j - 1], std::max(dp[i]) + nums[j - 1])
i ranges from j - k to j - 1
*/
```

### [208. Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/)

#### tag - 好题，trie 的基石题目

```cpp
class Trie {
private:
    struct TrieNode {
        std::vector<TrieNode*> children = std::vector<TrieNode*>(26, nullptr);
        bool isEnd = false;
    };

    TrieNode* root;

    TrieNode* walk(const std::string& word) {
        auto node = root;

        for (const auto ch : word) {
            int index = ch - 'a';

            if (!node->children[index]) {
                return nullptr;
            }

            node = node->children[index];
        }

        return node;
    }

public:
    Trie() {
        root = new TrieNode();
    }
    
    void insert(string word) {
        auto node = root;

        for (const auto ch : word) {
            int index = ch - 'a';

            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->isEnd = true;
    }
    
    bool search(string word) {
        auto node = walk(word);
        return node && node->isEnd;
    }
    
    bool startsWith(string prefix) {
        auto node = walk(prefix);
        return node != nullptr;
    }
};

/*
Time Complexity: O(L), where L is word.size()
Space Complexity: O(L)
*/

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
```

### [211. Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/)

#### tag - 好题，如何在 Trie 中使用通配符可以通过 dfs 解决

```cpp
class WordDictionary {
private:
    struct TrieNode {
        std::vector<TrieNode*> children = std::vector<TrieNode*>(26, nullptr);
        bool isEnd = false;
    };

    TrieNode* root;

    void dfs(const std::string& word, TrieNode* node, int startIndex, bool& isFound) {
        // base case
        if (!node || isFound) {
            return;
        }

        if (startIndex == word.size()) {
            isFound = node->isEnd;
            return;
        }

        auto ch = word[startIndex];

        if (ch == '.') {
            for (const auto child : node->children) {
                dfs(word, child, startIndex + 1, isFound);
                if (isFound) {
                    return;
                }
            }
        } else {
            int index = ch - 'a';

            node = node->children[index];

            dfs(word, node, startIndex + 1, isFound);
        }
    }

public:
    WordDictionary() {
        root = new TrieNode();
    }
    
    void addWord(string word) {
        auto node = root;

        for (const auto ch : word) {
            int index = ch - 'a';

            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->isEnd = true;
    }
    
    bool search(string word) {
        bool isFound = false;
        dfs(word, root, 0, isFound);
        return isFound;
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
```

### [1268. Search Suggestions System](https://leetcode.com/problems/search-suggestions-system/)

#### tag - 好题，这道题不存储 isEnd，而是存储 product，每次遇到前缀，就 dfs 往下去搜索所有的字符串

```cpp
class Solution {
private:
    struct TrieNode {
        std::vector<TrieNode*> children = std::vector<TrieNode*>(26, nullptr);
        std::string product;
    };

    TrieNode* root = nullptr;

    void insert(const std::string& product) {
        auto node = root;

        for (const auto ch : product) {
            int index = ch - 'a';

            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->product = product;
    }

    void dfs(TrieNode* node, std::vector<string>& words) {
        // base case
        if (!node || words.size() >= 3) {
            return;
        }

        if (!node->product.empty()) {
            words.push_back(node->product);
        }

        for (const auto child : node->children) {
            if (!child) {
                continue;
            }

            dfs(child, words);

            if (words.size() >= 3) {
                return;
            }
        }
    }

public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        // edge case
        if (products.empty() || searchWord.empty()) {
            return {};
        }

        root = new TrieNode();

        for (const auto& product : products) {
            insert(product);
        }

        std::vector<std::vector<string>> res;
        const int n = searchWord.size();
        auto node = root;

        for (const auto ch : searchWord) {
            int index = ch - 'a';

            if (node) {
                node = node->children[index];
            }

            std::vector<string> words;
            dfs(node, words);

            res.push_back(std::move(words));
        }

        return res;
    }
};
```

### [767. Reorganize String](https://leetcode.com/problems/reorganize-string/)

#### tag - 好题，用 max heap，思路很巧妙，建议直接背思路

```cpp
class Solution {
public:
    string reorganizeString(string s) {
        // edge case
        if (s.empty()) {
            return "";
        }

        std::unordered_map<char, int> freq; // key: char, value: frequency
        for (const auto ch : s) {
            ++freq[ch];
        }

        using T = std::pair<char, int>;

        // max heap
        auto cmp = [](const auto& a, const auto& b) {
            return a.second < b.second;
        };
        std::priority_queue<T, std::vector<T>, decltype(cmp)> pq(cmp);

        for (const auto& p : freq) {
            pq.push(p);
        }

        std::string res;
        T prev = {' ', 0};

        while (!pq.empty()) {
            auto [ch, count] = pq.top();
            res.push_back(ch);
            pq.pop();

            if (prev.second > 0) {
                pq.push(prev);
            }

            prev = {ch, count - 1};
        }

        return res.size() == s.size() ? res : "";
    }
};

/*
Time Complexity: O(n + k * log(k) + n * log(k)) = O(n * log(k)), where k is freq.size(), n is s.size()
Space Complexity: O(n)
*/
```

### [621. Task Scheduler](https://leetcode.com/problems/task-scheduler/)

#### tag - 这题太难了，完全不会，需要多做

```cpp
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        // edge case
        if (tasks.empty()) {
            return 0;
        }

        if (n < 0) {
            return -1;
        }

        std::unordered_map<char, int> freq; // key: char, value: count
        for (const auto ch : tasks) {
            ++freq[ch];
        }

        std::priority_queue<int, std::vector<int>, std::less<int>> pq;

        for (const auto& [ch, count] : freq) {
            pq.push(count);
        }

        // first: remaining count, second: ready time
        std::queue<std::pair<int, int>> cooldown;

        int time = 0;

        while (!pq.empty() || !cooldown.empty()) {
            ++time;

            while (!cooldown.empty() && cooldown.front().second <= time) {
                pq.push(cooldown.front().first);
                cooldown.pop();
            }

            if (!pq.empty()) {
                int count = pq.top();
                pq.pop();

                --count;

                if (count > 0) {
                    cooldown.push({count, time + n + 1});
                }
            }
        }

        return time;
    }
};

/*
AAABB, n = 2
use maxHeap: A -> B -> idle -> A -> B -> idle -> A
B -> A -> idle -> B -> A -> idle -> idle -> A
*/
```

### [739. Daily Temperatures](https://leetcode.com/problems/daily-temperatures/)

#### tag - 好题，单调栈的经典例题

#### for (int i = 0; i < n; ++i)

```cpp
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // edge case
        if (temperatures.empty()) {
            return {};
        }

        const int n = temperatures.size();
        std::vector<int> res(n, 0);
        std::stack<int> stk;

        for (int i = 0; i < n; ++i) {
            while (!stk.empty() && temperatures[i] > temperatures[stk.top()]) {
                auto prev = stk.top();
                stk.pop();

                res[prev] = i - prev;
            }

            stk.push(i);
        }

        return res;
    }
};

/*
time complexity: O(n), where n is temperatures.size()
space complexity: O(n)

5 1 1 6 2
3 2 1 0 0

1th
stk: 0

2nd
stk: 0 1

3rd
stk: 0 1 2

4th
stk: 3

5th
stk: 3 4
*/
```

#### for (int i = n - 1; i >= 0; --i)

```cpp
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // edge case
        if (temperatures.empty()) {
            return {};
        }

        const int n = temperatures.size();
        std::vector<int> res(n, 0);
        std::stack<int> stk;

        for (int i = n - 1; i >= 0; --i) {
            while (!stk.empty() && temperatures[i] >= temperatures[stk.top()]) {
                stk.pop();
            }

            if (!stk.empty()) {
                res[i] = stk.top() - i;
            }

            stk.push(i);
        }

        return res;
    }
};

/*
time complexity: O(n), where n is temperatures.size()
space complexity: O(n)

5 1 1 6 2
3 2 1 0 0

1th
i: 4
stk: 4

2nd
i: 3
stk: 3

3rd
i: 2
stk: 3 2

4th
i: 1
stk: 3 1

5th
i: 0
stk: 3 0
*/
```

### [1944. Number of Visible People in a Queue](https://leetcode.com/problems/number-of-visible-people-in-a-queue/)

#### tag - 好题，这道题思路很巧妙，要注意，stk pop 后，如果当前栈不为空，栈顶的元素还能看到当前元素，要把 ++res[stk.top()]

```cpp
class Solution {
public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        // edge case
        if (heights.empty()) {
            return {};
        }

        const int n = heights.size();
        std::vector<int> res(n, 0);
        std::stack<int> stk;

        for (int i = 0; i < n; ++i) {
            while (!stk.empty() && heights[i] > heights[stk.top()]) {
                auto prev = stk.top();
                stk.pop();

                ++res[prev];
            }

            if (!stk.empty()) {
                ++res[stk.top()];
            }

            stk.push(i);
        }

        return res;
    }
};

/*
time complexity: O(n), where n is heights.size()
space complexity: O(n)

index:      0,  1,  2,  3,  4,  5
heights:    10, 6,  8,  5,  11, 9
res:        3,  1,  2,  1,  1,  0

1st
stk: 0
res: 0,0,0,0,0,0

2nd
stk: 0,1
res: 1,0,0,0,0,0

3rd
stk: 0,2
res: 2,1,0,0,0,0

4th
stk: 0,2,3
res: 2,1,1,0,0,0

5th
stk: 4
res: 3,1,2,1,0,0

6th
stk: 4,5
res: 3,1,2,1,1,0
*/
```

### [392. Is Subsequence](https://leetcode.com/problems/is-subsequence/)

#### tag - two pointers + greedy

```cpp
class Solution {
public:
    bool isSubsequence(string s, string t) {
        int i = 0;
        int j = 0;

        while (i < s.size() && j < t.size()) {
            if (s[i] == t[j]) {
                ++i;
            }

            ++j;
        }

        return i == s.size();
    }
};
```

### [57. Insert Interval](https://leetcode.com/problems/insert-interval/)

#### sweep line

```cpp
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        // edge case
        if (intervals.empty()) {
            return {newInterval};
        } else if (newInterval.empty()) {
            return intervals;
        }

        using T = std::pair<int, int>;

        std::vector<T> events;
        for (const auto& interval : intervals) {
            const auto start = interval[0];
            const auto end = interval[1];

            events.push_back({start, 1});
            events.push_back({end, -1});
        }

        events.push_back({newInterval[0], 1});
        events.push_back({newInterval[1], -1});

        std::sort(events.begin(), 
                  events.end(), 
                  [](const T& a, const T& b) {
            if (a.first == b.first) {
                return a.second > b.second; // make sure 1 is before -1
            }

            return a.first < b.first;
        });

        std::vector<std::vector<int>> res;
        int start = 0;
        int activeInterval = 0;

        for (const auto& [time, delta] : events) {
            activeInterval += delta;

            if (activeInterval == 1 && delta == 1) {
                start = time;
            }

            if (activeInterval == 0 && delta == -1) {
                int end = time;
                res.push_back({start, end});
            }
        }

        return res;
    }
};
```

#### 常规方法

```cpp
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        // edge case
        if (intervals.empty()) {
            return {newInterval};
        } else if (newInterval.empty()) {
            return intervals;
        }

        std::vector<std::vector<int>> res;
        int newStart = newInterval[0];
        int newEnd = newInterval[1];
        bool isInserted = false;

        for (const auto& interval : intervals) {
            const auto start = interval[0];
            const auto end = interval[1];

            if (end < newInterval[0]) {
                res.push_back(interval);
            } else if (start > newInterval[1]) {
                if (!isInserted) {
                    isInserted = true;
                    res.push_back({newStart, newEnd});
                }
                res.push_back(interval);
            } else {
                newStart = std::min(newStart, start);
                newEnd = std::max(newEnd, end);
            }
        }

        if (!isInserted) {
            res.push_back({newStart, newEnd});
        }

        return res;
    }
};
```

### [846. Hand of Straights](https://leetcode.com/problems/hand-of-straights/)

#### tag - 用贪心和 std::map，用 std::map 这个数据结构的思路很巧妙

```cpp
class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        // edge case
        if (hand.empty() || groupSize <= 0) {
            return false;
        }

        const int n = hand.size();

        if (n % groupSize != 0) {
            return false;
        }

        std::map<int, int> freq; // key: card, value: count
        for (const auto num : hand) {
            ++freq[num];
        }

        while (!freq.empty()) {
            auto start = freq.begin()->first;

            for (int i = 0; i < groupSize; ++i) {
                auto nextCard = freq.find(start + i);
                if (nextCard == freq.end()) {
                    return false;
                }

                --nextCard->second;
                if (nextCard->second == 0) {
                    freq.erase(nextCard);
                }
            }
        }

        return true;
    }
};

/*
time complexity: O(n * log(k) + n / g * g * log(k)) = O(n * log(k)), where n is hand.size(), k is the size of unique cards, g is groupSize
space complexity: O(k)
*/
```

### [1296. Divide Array in Sets of K Consecutive Numbers](https://leetcode.com/problems/divide-array-in-sets-of-k-consecutive-numbers/)

#### tag - 和上一题 846 一模一样

```cpp
class Solution {
public:
    bool isPossibleDivide(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return false;
        }

        const int n = nums.size();

        if (n % k != 0) {
            return false;
        }

        std::map<int, int> freq; // key: num, value: count
        for (const auto num : nums) {
            ++freq[num];
        }

        while (!freq.empty()) {
            auto start = freq.begin()->first;

            for (int i = 0; i < k; ++i) {
                auto nextNum = freq.find(start + i);
                if (nextNum == freq.end()) {
                    return false;
                }

                --nextNum->second;
                if (nextNum->second == 0) {
                    freq.erase(nextNum);
                }
            }
        }

        return true;
    }
};
```

### [121. Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/)

#### tag - 好题，股票问题的起点，可以用 greedy 或者 dp 做

#### greedy

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // edge case
        if (prices.empty()) {
            return 0;
        }

        int minPrice = INT_MAX;
        int maxProfit = INT_MIN;

        for (const auto price : prices) {
            minPrice = std::min(minPrice, price);
            maxProfit = std::max(maxProfit, price - minPrice);
        }

        return maxProfit;
    }
};
```

#### dp

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // edge case
        if (prices.empty()) {
            return 0;
        }

        const int n = prices.size();

        // define a dp table
        // dp[i][0]: max profit without holding a stock in prices[0...i - 1]
        // dp[i][1]: max profit with holding a stock in prices[0...i - 1]
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(2, 0));

        // initialize dp table
        dp[1][0] = 0;
        dp[1][1] = -prices[0];

        for (int i = 2; i <= n; ++i) {
            dp[i][0] = std::max(dp[i - 1][0], dp[i - 1][1] + prices[i - 1]);
            dp[i][1] = std::max(dp[i - 1][1], -prices[i - 1]);
        }

        return dp[n][0];
    }
};
```

### [122. Best Time to Buy and Sell Stock II](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/)

#### tag - 上一题 121 的进阶版，同样可以用 greedy 或者 dp 做

#### greedy

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // edge cases
        if (prices.empty()) {
            return 0;
        }

        const int n = prices.size();

        int maxProfit = 0;

        for (int i = 1; i < n; ++i) {
            if (prices[i] > prices[i - 1]) {
                maxProfit += prices[i] - prices[i - 1];
            }
        }

        return maxProfit;
    }
};
```

#### dp

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // edge cases
        if (prices.empty()) {
            return 0;
        }

        const int n = prices.size();

        // define a dp table
        // dp[i][0] represents max profix without holding stock in prices[0...i - 1]
        // dp[i][1] represents max profix with holding stock in prices[0...i - 1]
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(2, 0));

        // initialize dp table
        dp[1][0] = 0;
        dp[1][1] = -prices[0];

        // dp state transition
        for (int i = 2; i <= n; ++i) {
            dp[i][0] = std::max(dp[i - 1][0], dp[i - 1][1] + prices[i - 1]);
            dp[i][1] = std::max(dp[i - 1][1], dp[i - 1][0] - prices[i - 1]);
        }

        return dp[n][0];
    }
};
```

### [862. Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/)

#### tag - 太难了这道题，建议先写 brute force 的代码，再优化成 monotonic queue，代码直接背吧，太难了，需要做很多次才能理解

#### TLE, double for loops 

```cpp
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) {
            return -1;
        }

        const int n = nums.size();

        // prefix[i] represents the sum of the first i elements in nums
        std::vector<long long> prefix(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            prefix[i] = prefix[i - 1] + nums[i - 1];
        }

        // target: prefix[right] - prefix[left] >= k, and make right - left minimal
        // [left, right)
        int res = INT_MAX;

        for (int right = 1; right <= n; ++right) {
            for (int left = 0; left < right; ++left) {
                if (prefix[right] - prefix[left] >= k) {
                    res = std::min(res, right - left);
                }
            }
        }

        return res == INT_MAX ? -1 : res;
    }
};
```

#### prefix + monotonic queue

```cpp
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) {
            return -1;
        }

        const int n = nums.size();

        // prefix[i] represents the sum of the first i elements in nums
        std::vector<long long> prefix(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            prefix[i] = prefix[i - 1] + nums[i - 1];
        }

        // target: prefix[right] - prefix[left] >= k, and make right - left minimal
        // [left, right)
        int res = INT_MAX;
        std::deque<int> dq;
        dq.push_back(0);

        for (int right = 1; right <= n; ++right) {
            while (!dq.empty() && prefix[right] - prefix[dq.front()] >= k) {
                res = std::min(res, right - dq.front());
                dq.pop_front();
            }

            while (!dq.empty() && prefix[right] <= prefix[dq.back()]) {
                dq.pop_back();
            }

            dq.push_back(right);
        }

        return res == INT_MAX ? -1 : res;
    }
};

/*
time complexity: O(n), where n is nums.size()
space complexity: O(n)
*/
```

### [674. Longest Continuous Increasing Subsequence](https://leetcode.com/problems/longest-continuous-increasing-subsequence/)

#### greedy

```cpp
class Solution {
public:
    int findLengthOfLCIS(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();

        int res = 1;
        int curLength = 1;

        for (int i = 1; i < n; ++i) {
            if (nums[i] > nums[i - 1]) {
                ++curLength;
                res = std::max(res, curLength);
            } else {
                curLength = 1;
            }
        }

        return res;
    }
};
```

### [3738. Longest Non-Decreasing Subarray After Replacing at Most One Element](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)

#### tag - 好题，思路很巧妙，用两个 dp 来做，然后这道题注意处理 edge cases

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();
        
        // define dp table
        // left[i]: length of the longest non-decreasing subarray ending at index i
        // right[i]: length of the longest non-decreasing subarray starting at index i
        std::vector<int> leftDp(n, 1);
        std::vector<int> rightDp(n, 1);

        // initialize dp table
        int maxLeft = 1;
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                leftDp[i] = leftDp[i - 1] + 1;
                maxLeft = std::max(maxLeft, leftDp[i]);
            }
        }

        if (leftDp[n - 1] == n) {
            return n;
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                rightDp[i] = rightDp[i + 1] + 1;
            }
        }

        int res = maxLeft + 1;

        for (int i = 1; i < n - 1; ++i) {
            if (nums[i - 1] <= nums[i + 1]) {
                res = std::max(res, leftDp[i - 1] + 1 + rightDp[i + 1]);
            }
        }

        return res;
    }
};
```

### [642. Design Search Autocomplete System](https://leetcode.com/problems/design-search-autocomplete-system/)

#### tag - 挺简单的，就是要注意处理空格

```cpp
class AutocompleteSystem {
private:
    struct TrieNode {
        std::vector<TrieNode*> children = std::vector<TrieNode*>(27, nullptr);
        int time = 0;
        std::string sentence;
    };

    TrieNode* root = nullptr;
    std::string inputStr;

    void insert(const std::string& sentence, int time = 1) {
        auto node = root;

        for (const auto ch : sentence) {
            int index = ch - 'a';
            if (ch == ' ') {
                index = 26;
            }

            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->sentence = sentence;
        node->time += time;
    }

    void dfs(TrieNode* node, 
             std::vector<std::pair<int, std::string>>& outputs) {
        // base case
        if (!node) {
            return;
        }

        if (!node->sentence.empty()) {
            outputs.push_back({node->time, node->sentence});
        }

        for (const auto child : node->children) {
            if (!child) {
                continue;
            }
            
            dfs(child, outputs);
        }
    }

public:
    AutocompleteSystem(vector<string>& sentences, vector<int>& times) {
        // edge case
        if (sentences.size() != times.size()) {
            return;
        }

        root = new TrieNode();

        const int n = sentences.size();
        for (int i = 0; i < n; ++i) {
            insert(sentences[i], times[i]);
        }
    }
    
    vector<string> input(char c) {
        if (c == '#') {
            insert(inputStr);
            inputStr.clear();
            return {};
        }

        inputStr.push_back(c);

        auto node = root;

        for (const auto ch : inputStr) {
            int index = ch - 'a';
            if (ch == ' ') {
                index = 26;
            }

            if (!node->children[index]) {
                return {};
            }

            node = node->children[index];
        }

        std::vector<std::pair<int, std::string>> outputs;

        dfs(node, outputs);

        std::sort(outputs.begin(), outputs.end(), [](const auto& a, const auto& b) {
            if (a.first == b.first) {
                return a.second < b.second;
            }

            return a.first > b.first;
        });

        std::vector<std::string> res;
        for (int i = 0; i < std::min(3, (int)outputs.size()); ++i) {
            res.push_back(outputs[i].second);
        }

        return res;
    }
};

/**
 * Your AutocompleteSystem object will be instantiated and called as such:
 * AutocompleteSystem* obj = new AutocompleteSystem(sentences, times);
 * vector<string> param_1 = obj->input(c);
 */
```

### [42. Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/)

#### tag - 好题，思路很巧妙

#### dp

```cpp
class Solution {
public:
    int trap(vector<int>& height) {
        // edge case
        if (height.size() < 3) {
            return 0;
        }

        const int n = height.size();

        // leftMax[i]: maximum height in height[0...i]
        // rightMax[i]: maximum height in height[i...n - 1]
        std::vector<int> leftMax(n, 0);
        std::vector<int> rightMax(n, 0);

        for (int i = 1; i < n; ++i) {
            leftMax[i] = std::max(leftMax[i - 1], height[i - 1]);
        }

        for (int i = n - 2; i >= 0; --i) {
            rightMax[i] = std::max(rightMax[i + 1], height[i + 1]);
        }

        int res = 0;

        for (int i = 1; i < n - 1; ++i) {
            res += std::max(0, std::min(leftMax[i], rightMax[i]) - height[i]);
        }

        return res;
    }
};
```

#### 双指针

```cpp
class Solution {
public:
    int trap(vector<int>& height) {
        // edge case
        if (height.size() < 3) {
            return 0;
        }

        const int n = height.size();

        int left = 0;
        int right = n - 1;

        int leftMax = 0;
        int rightMax = 0;
        int res = 0;

        while (left < right) {
            leftMax = std::max(leftMax, height[left]);
            rightMax = std::max(rightMax, height[right]);

            if (leftMax < rightMax) {
                res += leftMax - height[left];
                ++left;
            } else {
                res += rightMax - height[right];
                --right;
            }
        }

        return res;
    }
};
```

### [407. Trapping Rain Water II](https://leetcode.com/problems/trapping-rain-water-ii/)

#### tag - 好题，非常牛的思路，Min Heap + Multi-source BFS

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1},
    };

public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        // edge case
        if (heightMap.size() < 3 || heightMap[0].size() < 3) {
            return 0;
        }

        const int m = heightMap.size();
        const int n = heightMap[0].size();

        // {height, row, column}
        using Node = std::tuple<int, int, int>;
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

        std::vector<std::vector<bool>> visited(m, std::vector<bool>(n, false));

        // initialize: push all boundary cells into min heap
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == 0 || i == m - 1 ||
                    j == 0 || j == n - 1) {
                    pq.push({heightMap[i][j], i, j});
                    visited[i][j] = true;
                }
            }
        }

        int res = 0;

        while (!pq.empty()) {
            auto [height, i, j] = pq.top();
            pq.pop();

            for (const auto& [dx, dy] : directions) {
                const int x = i + dx;
                const int y = j + dy;

                if (x < 0 || x >= m ||
                    y < 0 || y >= n) {
                    continue;
                }

                if (visited[x][y]) {
                    continue;
                }

                int nextHeight = heightMap[x][y];
                res += std::max(0, height - nextHeight);

                pq.push({std::max(height, nextHeight), x, y});
                visited[x][y] = true;
            }
        }

        return res;
    }
};

/*
time complexity: O(m * n * log(m * n))
space complexity: O(m * n)
*/
```

### [778. Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/)

#### tag - 这道题其实可以不做 Relaxation。778 是一个比较特殊的 Dijkstra 问题。Min Heap 保证节点按照 time 从小到大取出，因此第一次发现某个节点时，就已经找到了到达它的最优水位。所以完全可以用我注释的代码，或者直接用一个 visited

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

public:
    int swimInWater(vector<vector<int>>& grid) {
        // edge case
        if (grid.empty() || grid.size() != grid[0].size()) {
            return 0;
        }

        const int n = grid.size();
        std::vector<std::vector<int>> times(n, std::vector<int>(n, INT_MAX));

        // {time, i, j}
        using Node = std::tuple<int, int, int>;
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
        
        pq.push({grid[0][0], 0, 0});
        times[0][0] = grid[0][0];

        while (!pq.empty()) {
            auto [time, i, j] = pq.top();
            pq.pop();

            if (time > times[i][j]) {
                continue;
            }

            if (i == n - 1 && j == n - 1) {
                break;
            }

            for (const auto& [dx, dy] : directions) {
                const auto x = i + dx;
                const auto y = j + dy;

                if (x < 0 || x >= n ||
                    y < 0 || y >= n) {
                    continue;
                }

                // if (times[x][y] != INT_MAX) {
                //     continue;
                // }

                auto newTime = std::max(time, grid[x][y]);
                if (newTime < times[x][y]) {
                    times[x][y] = newTime;
                    pq.push({newTime, x, y});
                }
            }
        }

        return times[n - 1][n - 1];
    }
};

/*
find a fastest path from (0, 0) to (n - 1, n - 1), and res will be the max num of this path since the speed is limitless
*/
```

### [84. Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/)

#### tag - 单调栈的又一经典运用，需要理解，但原理和之前的几道题有些类似，从 i 出发，寻找 left 和 right 比 heights[i] 小的，也是先构造 left 和 right 数组，最后重新遍历一遍数组得到答案

```cpp
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        // edge case
        if (heights.empty()) {
            return 0;
        }

        const int n = heights.size();

        // left[i]: index of the first smaller element to the left
        // right[i]: index of the first smaller element to the right
        std::vector<int> left(n, -1);
        std::vector<int> right(n, n);

        std::stack<int> stk;

        for (int i = 0; i < n; ++i) {
            while (!stk.empty() && heights[stk.top()] >= heights[i]) {
                stk.pop();
            }

            if (!stk.empty()) {
                left[i] = stk.top();
            }

            stk.push(i);
        }

        while (!stk.empty()) {
            stk.pop();
        }

        for (int i = n - 1; i >= 0; --i) {
            while (!stk.empty() && heights[stk.top()] >= heights[i]) {
                stk.pop();
            }

            if (!stk.empty()) {
                right[i] = stk.top();
            }

            stk.push(i);
        }

        int res = 0;

        for (int i = 0; i < n; ++i) {
            int width = right[i] - left[i] - 1;
            res = std::max(res, heights[i] * width);
        }

        return res;
    }
};
```

### [85. Maximal Rectangle](https://leetcode.com/problems/maximal-rectangle/)

#### tag - 思路太难了，直接背吧... 子问题可以直接复用上一题 84 的代码

```cpp
class Solution {
private:
    int largestRectangleArea(const vector<int>& heights) {
        // edge case
        if (heights.empty()) {
            return 0;
        }

        const int n = heights.size();

        // left[i]: index of the first smaller element to the left
        // right[i]: index of the first smaller element to the right
        std::vector<int> left(n, -1);
        std::vector<int> right(n, n);

        std::stack<int> stk;

        for (int i = 0; i < n; ++i) {
            while (!stk.empty() && heights[stk.top()] >= heights[i]) {
                stk.pop();
            }

            if (!stk.empty()) {
                left[i] = stk.top();
            }

            stk.push(i);
        }

        while (!stk.empty()) {
            stk.pop();
        }

        for (int i = n - 1; i >= 0; --i) {
            while (!stk.empty() && heights[stk.top()] >= heights[i]) {
                stk.pop();
            }

            if (!stk.empty()) {
                right[i] = stk.top();
            }

            stk.push(i);
        }

        int res = 0;

        for (int i = 0; i < n; ++i) {
            int width = right[i] - left[i] - 1;
            res = std::max(res, heights[i] * width);
        }

        return res;
    }

public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        // edge case
        if (matrix.empty() || matrix[0].empty()) {
            return 0;
        }

        const int m = matrix.size();
        const int n = matrix[0].size();
        
        std::vector<int> heights(n, 0);

        int res = 0;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (matrix[i][j] == '1') {
                    ++heights[j];
                } else {
                    heights[j] = 0;
                }
            }

            res = std::max(res, largestRectangleArea(heights));
        }

        return res;
    }
};
```

### [3026. Maximum Good Subarray Sum](https://leetcode.com/problems/maximum-good-subarray-sum/)

#### tag - 这道题思路太巧妙了，完全是 LeetCode 560. Subarray Sum Equals K 的进化版，虽然都是用的 prefix + hashmap。但这道题的 Hash Map 存储的是最小前缀和，而不是出现次数。我一开始想的是 Hash Map 里存的 left 的 index，但存 MinPrefix 又简单又易懂，还保证了 left < right。绝对的好题，需要多做。

#### TLE

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return -1; // error code
        }

        const int n = nums.size();

        std::vector<long long> prefix(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            prefix[i] = prefix[i - 1] + nums[i - 1];
        }

        long long res = LLONG_MIN;
        // [left, right)
        for (int right = 1; right <= n; ++right) {
            for (int left = 0; left < right; ++left) {
                if (std::abs(nums[left] - nums[right - 1]) == k) {
                    res = std::max(res, prefix[right] - prefix[left]);
                }
            }
        }

        return res == LLONG_MIN ? 0 : res;
    }
};

/*
time complexity: O(n * n)
space complexity: O(n)
*/
```

#### prefix + hashmap

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k <= 0) {
            return -1; // error code
        }

        const int n = nums.size();

        std::vector<long long> prefix(n + 1, 0);

        std::unordered_map<int, long long> num2MinPrefix;

        long long res = LLONG_MIN;
        // [left, right)
        for (int right = 1; right <= n; ++right) {
            prefix[right] = prefix[right - 1] + nums[right - 1];

            const int num = nums[right - 1];

            const int target1 = num - k;
            const int target2 = num + k;

            for (const auto target : {target1, target2}) {
                if (num2MinPrefix.count(target)) {
                    res = std::max(res, prefix[right] - num2MinPrefix[target]);
                }
            }

            // update num2MinPrefix
            if (!num2MinPrefix.count(num)) {
                num2MinPrefix[num] = prefix[right - 1];
            } else {
                num2MinPrefix[num] = std::min(num2MinPrefix[num], prefix[right - 1]);
            }
        }

        return res == LLONG_MIN ? 0 : res;
    }
};

/*
time complexity: O(n)
space complexity: O(n)

nums[right - 1] = nums[left] + k or nums[left] - k
*/
```

### [204. Count Primes](https://leetcode.com/problems/count-primes/)

#### brute force, TLE

```cpp
class Solution {
private:
    bool isPrime(int n) {
        if (n <= 1) {
            return false;
        }

        for (int i = 2; i <= n / i; ++i) {
            if (n % i == 0) {
                return false;
            }
        }

        return true;
    }

public:
    int countPrimes(int n) {
        // edge case
        if (n < 0) {
            return -1;
        }

        int res = 0;

        for (int i = 2; i < n; ++i) {
            if (isPrime(i)) {
                ++res;
            }
        }

        return res;
    }
};
```

### [1293. Shortest Path in a Grid with Obstacles Elimination](https://leetcode.com/problems/shortest-path-in-a-grid-with-obstacles-elimination/)

#### tag - 好题，三维状态的 bfs，等于给普通网格 bfs 多加了个状态

```cpp
class Solution {
private:
    static inline const std::vector<std::pair<int, int>> directions = {
        {0, 1},
        {0, -1},
        {1, 0},
        {-1, 0},
    };

public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        // edge case
        if (grid.empty() || grid[0].empty() || k < 0) {
            return -1;
        }

        const int m = grid.size();
        const int n = grid[0].size();

        // {i, j, remaining eliminations}
        using Node = std::tuple<int, int, int>;
        std::queue<Node> q;

        std::vector<std::vector<std::vector<bool>>> visited(
            m, std::vector<std::vector<bool>>(
                n, std::vector<bool>(k + 1, false)
            )
        );

        q.push({0, 0, k});
        visited[0][0][k] = true;

        int steps = 0;

        while (!q.empty()) {
            auto size = q.size();

            while (size--) {
                auto [i, j, remaining] = q.front();
                q.pop();

                if (i == m - 1 && j == n - 1) {
                    return steps;
                }

                for (const auto& [dx, dy] : directions) {
                    const auto x = i + dx;
                    const auto y = j + dy;

                    if (x < 0 || x >= m ||
                        y < 0 || y >= n) {
                        continue;
                    }

                    int nextRemaining = remaining - grid[x][y];

                    if (nextRemaining < 0) {
                        continue;
                    }

                    if (visited[x][y][nextRemaining]) {
                        continue;
                    }

                    q.push({x, y, nextRemaining});
                    visited[x][y][nextRemaining] = true;
                }
            }

            ++steps;
        }

        return -1;
    }
};

/*
time complexity: O(m * n * k)
space complexity: O(m * n * k)
*/
```

### [444. Sequence Reconstruction](https://leetcode.com/problems/sequence-reconstruction/)

#### tag - 好题，我挺喜欢的

```cpp
class Solution {
public:
    bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences) {
        // edge case
        if (nums.empty() || sequences.empty()) {
            return false;
        }

        const int n = nums.size();

        // build a directed adjacency list
        std::vector<std::vector<int>> graph(n + 1);
        std::vector<int> indegree(n + 1, 0);

        for (const auto& sequence : sequences) {
            for (int i = 1; i < sequence.size(); ++i) {
                graph[sequence[i - 1]].push_back(sequence[i]);
                ++indegree[sequence[i]];
            }
        }

        std::queue<int> q;
        q.push(nums[0]);

        int i = 0;

        while (!q.empty()) {
            if (q.size() != 1) {
                return false;
            }

            auto cur = q.front();
            q.pop();

            if (cur != nums[i++]) {
                return false;
            }

            for (const auto neighbor : graph[cur]) {
                --indegree[neighbor];
                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        return i == n;
    }
};

/*
time complexity: O(V + E), where V is n, E is the total number of directed edges
space complexity: O(V + E)
*/
```

### [2392. Build a Matrix With Conditions](https://leetcode.com/problems/build-a-matrix-with-conditions/)

#### tag - 好题，最后构建 res 挺难的，挺绕

```cpp
class Solution {
private:
    std::vector<int> topologicalSort(int k, const std::vector<std::vector<int>>& conditions) {
        // build a directed adjacency list
        std::vector<std::vector<int>> graph(k + 1);
        std::vector<int> indegree(k + 1, 0);

        for (const auto& condition : conditions) {
            const int from = condition[0];
            const int to = condition[1];

            graph[from].push_back(to);
            ++indegree[to];
        }

        // initialize the queue
        std::queue<int> q;

        for (int i = 1; i <= k; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        std::vector<int> order;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            order.push_back(cur);

            for (const auto neighbor : graph[cur]) {
                --indegree[neighbor];

                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        if (order.size() != k) {
            return {};
        }

        return order;
    }

public:
    vector<vector<int>> buildMatrix(int k, vector<vector<int>>& rowConditions, vector<vector<int>>& colConditions) {
        // topological sort
        auto rowOrder = topologicalSort(k, rowConditions);
        auto colOrder = topologicalSort(k, colConditions);

        if (rowOrder.empty() || colOrder.empty()) {
            return {};
        }

        std::vector<int> rowPos(k + 1);
        std::vector<int> colPos(k + 1);

        for (int i = 1; i < k; ++i) {
            rowPos[rowOrder[i]] = i;
            colPos[colOrder[i]] = i;
        }

        std::vector<std::vector<int>> res(k, std::vector<int>(k, 0));

        for (int num = 1; num <= k; ++num) {
            res[rowPos[num]][colPos[num]] = num;
        }

        return res;
    }
};
```

### [3360. Stone Removal Game](https://leetcode.com/problems/stone-removal-game/)

#### tag - 就是模拟题

```cpp
class Solution {
public:
    bool canAliceWin(int n) {
        int take = 10;
        bool aliceTurn = true;

        while (n >= take) {
            n -= take;
            --take;
            aliceTurn = !aliceTurn;
        }

        return !aliceTurn;
    }
};
```

### [2337. Move Pieces to Obtain a String](https://leetcode.com/problems/move-pieces-to-obtain-a-string/)

#### tag - 好题，双指针，思路很巧妙，注意三个条件，1. 两个字符必须相同。2. 如果字符是 L，它的初始下标必须大于或等于目标下标。3. 如果字符是 R，它的初始下标必须小于或等于目标下标。

```cpp
class Solution {
public:
    bool canChange(string start, string target) {
        // edge case
        if (start.size() != target.size()) {
            return false;
        }

        const int n = start.size();

        int i = 0;
        int j = 0;

        while (i < n || j < n) {
            while (i < n && start[i] == '_') {
                ++i;
            }

            while (j < n && target[j] == '_') {
                ++j;
            }

            if (start[i] != target[j]) {
                return false;
            }

            if (start[i] == 'L' && i < j) {
                return false;
            }

            if (start[i] == 'R' && i > j) {
                return false;
            }

            ++i;
            ++j;
        }

        return true;
    }
};
```

### [777. Swap Adjacent in LR String](https://leetcode.com/problems/swap-adjacent-in-lr-string/)

#### tag - 和上一题 2337 一模一样

```cpp
class Solution {
public:
    bool canTransform(string start, string result) {
        // edge case
        if (start.size() != result.size()) {
            return false;
        }

        const int n = start.size();

        int i = 0;
        int j = 0;

        while (i < n || j < n) {
            while (i < n && start[i] == 'X') {
                ++i;
            }

            while (j < n && result[j] == 'X') {
                ++j;
            }

            if (start[i] != result[j]) {
                return false;
            }

            if (start[i] == 'L' && i < j) {
                return false;
            }

            if (start[i] == 'R' && i > j) {
                return false;
            }

            ++i;
            ++j;
        }

        return true;
    }
};
```

### [354. Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/)

#### tag - 好题，思路很巧妙，先排序，然后就是 leetcode 300. Longest Increasing Subsequence 的做法，需要多做。排序规则和 LIS 的模板代码都要琢磨

```cpp
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        // edge case
        if (envelopes.empty()) return 0;

        std::sort(envelopes.begin(), 
                  envelopes.end(), 
                  [](const auto& a, const auto& b) {
            if (a[0] == b[0]) {
                return a[1] > b[1];
            }

            return a[0] < b[0];
        });

        // tails[i] represents the smallest possible ending value of an increasing subsequence of length i + 1
        std::vector<int> tails;

        for (const auto& envelope : envelopes) {
            auto height = envelope[1];

            auto it = std::lower_bound(tails.begin(), tails.end(), height);

            if (it == tails.end()) {
                tails.push_back(height);
            } else {
                *it = height;
            }
        }

        return tails.size();
    }
};
```

### [1791. Find Center of Star Graph](https://leetcode.com/problems/find-center-of-star-graph/)

#### degree 数组

```cpp
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        const int n = edges.size() + 1;

        // edge case
        if (n == 0 || n == 2) {
            return -1;
        }

        if (n == 1) {
            return 1;
        }

        std::vector<int> degree(n + 1, 0);
        for (const auto& edge : edges) {
            const auto u = edge[0];
            const auto v = edge[1];

            ++degree[u];
            ++degree[v];

            if (degree[u] == n - 1) {
                return u;
            }

            if (degree[v] == n - 1) {
                return v;
            }
        }

        return -1;
    }
};
```

#### 优化版

```cpp
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        const int u = edges[0][0];
        const int v = edges[0][1];

        if (u == edges[1][0] || u == edges[1][1]) {
            return u;
        } else {
            return v;
        }
    }
};
```

### [168. Excel Sheet Column Title](https://leetcode.com/problems/excel-sheet-column-title/)

#### tag - 第一次面试 google 考了这道的变种题，完全不会

```cpp
class Solution {
public:
    string convertToTitle(int columnNumber) {
        // edge case
        if (columnNumber <= 0) {
            return "";
        }

        std::string res;

        while (columnNumber > 0) {
            --columnNumber;

            char letter = columnNumber % 26 + 'A';
            res.push_back(letter);

            columnNumber /= 26;
        }

        std::reverse(res.begin(), res.end());

        return res;
    }
};
```

### [32. Longest Valid Parentheses](https://leetcode.com/problems/longest-valid-parentheses/)

#### tag - 这道题直接用 stack 做吧，dp 太难理解了

#### 最开始自己写的栈版本

```cpp
class Solution {
public:
    int longestValidParentheses(string s) {
        // edge case
        if (s.empty()) {
            return 0;
        }

        const int n = s.size();

        std::stack<int> stk;
        int res = 0;

        for (int i = 0; i <= n; ++i) {
            if (!stk.empty() && i < n && s[stk.top()] == '(' && s[i] == ')') {
                stk.pop();
            } else {
                res = std::max(res, i - (stk.empty() ? -1 : stk.top()) - 1);
                stk.push(i);
            }
        }

        return res;
    }
};
```

#### 另一个 stack 版本

```cpp
class Solution {
public:
    int longestValidParentheses(string s) {
        // edge case
        if (s.empty()) {
            return 0;
        }

        const int n = s.size();

        std::stack<int> stk;
        stk.push(-1);
        int res = 0;

        for (int i = 0; i < n; ++i) {
            if (s[i] == '(') {
                stk.push(i);
            } else {
                stk.pop();

                if (stk.empty()) {
                    stk.push(i);
                } else {
                    res = std::max(res, i - stk.top());
                }
            }
        }

        return res;
    }
};
```

### [118. Pascal's Triangle](https://leetcode.com/problems/pascals-triangle/)

#### tag - 纯模拟题

```cpp
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        // edge case
        if (numRows < 1) {
            return {};
        } else if (numRows == 1) {
            return {{1}};
        }

        std::vector<std::vector<int>> res(numRows);
        res[0] = {1};
        res[1] = {1, 1};

        for (int row = 2; row < numRows; ++row) {
            res[row].resize(row + 1);
            res[row][0] = 1;
            res[row][row] = 1;

            for (int i = 1; i < row; ++i) {
                res[row][i] = res[row - 1][i - 1] + res[row - 1][i];
            }
        }

        return res;
    }
};
```

### [68. Text Justification](https://leetcode.com/problems/text-justification/)

#### tag - 纯模拟题，挺无聊的

```cpp
class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        // edge case
        if (words.empty() || maxWidth <= 0) {
            return {};
        }

        const int n = words.size();
        std::vector<std::string> res;

        // [left, right)
        int left = 0;

        while (left < n) {
            int right = left;
            int totalChars = 0;

            while (right < n 
                   && totalChars + words[right].size() + (right - left) <= maxWidth) {
                totalChars += words[right].size();
                ++right;
            }

            int totalSpaces = maxWidth - totalChars;
            int wordCount = right - left;

            std::string line;

            if (right == n || wordCount == 1) {
                for (int i = left; i < right; ++i) {
                    line += words[i];

                    if (i == right - 1) {
                        break;
                    }

                    line += ' ';
                }

                line += std::string(maxWidth - line.size(), ' ');
            } else {
                // distribute spaces evenly
                int gaps = wordCount - 1;
                int spacesPerGap = totalSpaces / gaps;
                int extraSpaces = totalSpaces % gaps;

                for (int i = left; i < right; ++i) {
                    line += words[i];

                    if (i == right - 1) {
                        break;
                    }

                    int spaces = spacesPerGap;

                    if (extraSpaces > 0) {
                        ++spaces;
                        --extraSpaces;
                    }

                    line += std::string(spaces, ' ');
                }
            }

            res.push_back(std::move(line));
            left = right;
        }

        return res;
    }
};
```

### [123. Best Time to Buy and Sell Stock III](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/)

#### tag - 好题，要应用到状态机，关键点在于是 at most 两次交易，所以可以把 second buy 也当作 first buy 来初始化

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // edge case
        if (prices.size() <= 1) {
            return 0;
        }

        const int n = prices.size();

        // define dp table
        // dp[i][0]: no transactions
        // dp[i][1]: first buy
        // dp[i][2]: first sell
        // dp[i][3]: second buy
        // dp[i][4]: second sell
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(5, 0));

        // initialize dp table
        dp[1][0] = 0;
        dp[1][1] = -prices[0];
        dp[1][2] = 0;
        dp[1][3] = -prices[0];
        dp[1][4] = 0;

        for (int i = 2; i <= n; ++i) {
            dp[i][1] = std::max(dp[i - 1][1], -prices[i - 1]);
            dp[i][2] = std::max(dp[i - 1][2], dp[i - 1][1] + prices[i - 1]);
            dp[i][3] = std::max(dp[i - 1][3], dp[i - 1][2] - prices[i - 1]);
            dp[i][4] = std::max(dp[i - 1][4], dp[i - 1][3] + prices[i - 1]);
        }

        return dp[n][4];
    }
};
```

### [188. Best Time to Buy and Sell Stock IV](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/)

#### tag - 上一题 leetcode 123 的拓展，注意 j 从 1 开始遍历

```cpp
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        // edge case
        if (prices.size() <= 1 || k <= 0) {
            return 0;
        }

        const int n = prices.size();

        // define dp table
        // dp[i][0]: no transactions
        // dp[i][j]: buy if j is odd, sell if j is even (j > 0)
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(2 * k + 1, 0));

        // initialize dp table
        for (int j = 1; j < 2 * k + 1; ++j) {
            if (j % 2 == 1) {
                dp[1][j] = -prices[0];
            }
        }

        for (int i = 2; i <= n; ++i) {
            for (int j = 1; j < 2 * k + 1; ++j) {
                if (j % 2 == 0) {
                    dp[i][j] = std::max(dp[i - 1][j], dp[i - 1][j - 1] + prices[i - 1]);
                } else {
                    dp[i][j] = std::max(dp[i - 1][j], dp[i - 1][j - 1] - prices[i - 1]);
                }
            }
        }

        return dp[n][2 * k];
    }
};
```

### [772. Basic Calculator III](https://leetcode.com/problems/basic-calculator-iii/)

#### tag - leetcode 227 的进阶版，加上个 dfs 递归调用就行

```cpp
class Solution {
private:
    int evaluate(const std::string& s, int& i) {
        const int n = s.size();

        std::stack<int> stk;
        int res = 0;
        int num = 0;
        char prevOp = '+';

        while (i < n) {
            auto ch = s[i];
            ++i;

            if (std::isdigit(ch)) {
                num = num * 10 + (ch - '0');
            }

            if (ch == '(') {
                num = evaluate(s, i);
            }

            if ((!std::isdigit(ch) && ch != '(' && ch != ' ') || i == n) {
                if (prevOp == '+') {
                    stk.push(num);
                } else if (prevOp == '-') {
                    stk.push(-num);
                } else if (prevOp == '*') {
                    auto prev = stk.top();
                    stk.pop();
                    stk.push(prev * num);
                } else if (prevOp == '/') {
                    auto prev = stk.top();
                    stk.pop();
                    stk.push(prev / num);
                }

                if (ch == ')') {
                    break;
                }

                prevOp = ch;
                num = 0;
            }
        }

        while (!stk.empty()) {
            res += stk.top();
            stk.pop();
        }

        return res;
    }

public:
    int calculate(string s) {
        int i = 0;
        return evaluate(s, i);
    }
};
```

### [2235. Add Two Integers](https://leetcode.com/problems/add-two-integers/)

#### tag - are you serious...

```cpp
class Solution {
public:
    int sum(int num1, int num2) {
        return num1 + num2;
    }
};
```

### [92. Reverse Linked List II](https://leetcode.com/problems/reverse-linked-list-ii/)

#### tag - 好题，可以多做

#### recursive

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
private:
    ListNode* reverse(ListNode* node, ListNode* afterRight) {
        // base case
        if (!node || node->next == afterRight) {
            return node;
        }

        auto newHead = reverse(node->next, afterRight);
        node->next->next = node;
        node->next = nullptr;

        return newHead;
    }

public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        // edge case
        if (!head || left == right) {
            return head;
        }

        auto dummyHead = new ListNode();
        dummyHead->next = head;

        auto beforeLeft = dummyHead;

        for (int i = 1; i < left; ++i) {
            beforeLeft = beforeLeft->next;
        }

        auto cur = beforeLeft->next;
        auto afterRight = cur;

        for (int i = left; i <= right; ++i) {
            afterRight = afterRight->next;
        }

        auto newHead = reverse(cur, afterRight);
        beforeLeft->next = newHead;
        cur->next = afterRight;

        return dummyHead->next;
    }
};
```

#### iterative

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        // edge case
        if (!head || left == right) {
            return head;
        }

        if (left > right) {
            return nullptr;
        }

        auto dummyHead = new ListNode();
        dummyHead->next = head;
        auto prev = dummyHead;

        for (int i = 1; i < left; ++i) {
            prev = prev->next;
        }

        auto cur = prev->next;

        for (int i = 0; i < right - left; ++i) {
            auto next = cur->next;

            cur->next = next->next;
            next->next = prev->next;
            prev->next = next;
        }

        return dummyHead->next;
    }
};
```

### [27. Remove Element](https://leetcode.com/problems/remove-element/)

#### tag - 左右指针适合删除元素很少，快慢指针适合需要保持顺序。快慢指针的原理是 fast：负责遍历数组，寻找需要保留的元素，slow：负责记录下一个需要写入的位置。

#### 左右指针

```cpp
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();

        int left = 0;
        int right = n - 1;
        while (left <= right && nums[right] == val) {
            --right;
        }

        while (left <= right) {
            if (nums[left] == val) {
                std::swap(nums[left], nums[right]);
                ++left;

                while (nums[right] == val) {
                    --right;
                }
            } else {
                ++left;
            }
        }

        return left;
    }
};
```

#### 快慢指针

```cpp
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();

        int slow = 0;
        int fast = 0;

        while (fast < n) {
            if (nums[fast] != val) {
                nums[slow] = nums[fast];

                ++slow;
                ++fast;
            } else {
                ++fast;
            }
        }

        return slow;
    }
};
```

### [26. Remove Duplicates from Sorted Array](https://leetcode.com/problems/remove-duplicates-from-sorted-array/)

#### 快慢指针

```cpp
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // edge case
        if (nums.empty()) {
            return 0;
        }

        const int n = nums.size();

        int slow = 0;
        int fast = 0;

        std::unordered_set<int> visited;

        while (fast < n) {
            if (!visited.count(nums[fast])) {
                visited.insert(nums[fast]);

                nums[slow] = nums[fast];

                ++slow;
                ++fast;
            } else {
                ++fast;
            }
        }

        return slow;
    }
};
```

### [189. Rotate Array](https://leetcode.com/problems/rotate-array/)

#### tag - 空间复杂度 O(1) 的 solution 思路很巧妙

#### 空间复杂度 O(n)

```cpp
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) {
            return;
        }

        const int n = nums.size();
        k %= n;
        if (k == 0) {
            return;
        }

        auto tmpNums = nums;

        for (int i = 0; i < n; ++i) {
            nums[(i + k) % n] = tmpNums[i];
        }
    }
};
```

#### 空间复杂度 O(1)

```cpp
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        // edge case
        if (nums.empty()) {
            return;
        }

        const int n = nums.size();
        k %= n;
        if (k == 0) {
            return;
        }

        std::reverse(nums.begin(), nums.end());
        std::reverse(nums.begin(), nums.begin() + k);
        std::reverse(nums.begin() + k, nums.end());
    }
};
```

### [1539. Kth Missing Positive Number](https://leetcode.com/problems/kth-missing-positive-number/)

```cpp
class Solution {
public:
    int findKthPositive(vector<int>& arr, int k) {
        // edge case
        if (arr.empty() || k < 1) {
            return -1;
        }

        const int n = arr.size();

        int cursor = 0;
        int i = 0;

        while (1) {
            ++cursor;
            
            if (i < n && arr[i] == cursor) {
                ++i;
            } else {
                --k;
                if (k == 0) {
                    return cursor;
                }
            }
        }

        return -1;
    }
};
```

### [949. Largest Time for Given Digits](https://leetcode.com/problems/largest-time-for-given-digits/)

#### tag - 优化版里加了一些 prune

#### 普通版

```cpp
class Solution {
private:
    bool isValidTime(const std::string& str) {
        const int hour = std::stoi(str.substr(0, 2));
        const int min = std::stoi(str.substr(2, 2));

        return hour >= 0 && hour <= 23 && min >= 00 && min <= 59;
    }

    bool isLatestTime(const std::string& a, const std::string& b) {
        const int hour1 = std::stoi(a.substr(0, 2));
        const int min1 = std::stoi(a.substr(2, 2));

        const int hour2 = std::stoi(b.substr(0, 2));
        const int min2 = std::stoi(b.substr(2, 2));

        if (hour1 == hour2) {
            return min1 > min2;
        }

        return hour1 > hour2;
    }

    void backtrack(const vector<int>& arr, 
                   vector<bool>& visited,
                   std::string& path,
                   std::string& res) {
        // collect result
        if (path.size() == 4) {
            if (!isValidTime(path)) {
                return;
            }

            if (res.empty()) {
                res = "0000";
            }

            if (isLatestTime(path, res)) {
                res = path;
            }

            return;
        }

        for (int i = 0; i < 4; ++i) {
            if (visited[i]) {
                continue;
            }

            // make decision
            visited[i] = true;
            int originalSize = path.size();
            path.append(std::to_string(arr[i]));

            backtrack(arr, visited, path, res);

            // cancel decision
            path.resize(originalSize);
            visited[i] = false;
        }
    }

public:
    string largestTimeFromDigits(vector<int>& arr) {
        // edge case
        if (arr.size() != 4) {
            return "";
        }

        std::string res;
        std::string path;
        vector<bool> visited(4, false);

        backtrack(arr, visited, path, res);

        return res.empty() ? res : res.insert(2, ":");
    }
};
```

#### 优化版

```cpp
class Solution {
private:
    void backtrack(const vector<int>& arr, 
                   vector<bool>& visited,
                   std::string& path,
                   std::string& res) {
        if (path.size() == 1) {
            if (path[0] > '2') {
                return;
            }
        }

        if (path.size() == 2 && path > "23") {
            return;
        }

        if (path.size() == 3) {
            if (path[2] > '5') {
                return;
            }
        }

        // collect result
        if (path.size() == 4) {
            res = std::max(res, path);
            return;
        }

        for (int i = 0; i < 4; ++i) {
            if (visited[i]) {
                continue;
            }

            // make decision
            visited[i] = true;
            int originalSize = path.size();
            path.append(std::to_string(arr[i]));

            backtrack(arr, visited, path, res);

            // cancel decision
            path.resize(originalSize);
            visited[i] = false;
        }
    }

public:
    string largestTimeFromDigits(vector<int>& arr) {
        // edge case
        if (arr.size() != 4) {
            return "";
        }

        std::string res;
        std::string path;
        vector<bool> visited(4, false);

        backtrack(arr, visited, path, res);

        return res.empty() ? res : res.insert(2, ":");
    }
};
```

### [359. Logger Rate Limiter](https://leetcode.com/problems/logger-rate-limiter/)

#### tag - 当数据量很大的时候，可以用 queue 来删除老旧的 log，unordered_set 来存储要打印的 message，当然更好的做法可以把 remove logic 放到另一个 thread 里去

#### 普通版

```cpp
class Logger {
private:
    std::unordered_map<std::string, int> messages;

public:
    Logger() {
        
    }
    
    bool shouldPrintMessage(int timestamp, string message) {
        if (messages.count(message) && timestamp - messages[message] < 10) {
            return false;
        }
        
        messages[message] = timestamp;
        return true;
    }
};

/**
 * Your Logger object will be instantiated and called as such:
 * Logger* obj = new Logger();
 * bool param_1 = obj->shouldPrintMessage(timestamp,message);
 */
```

#### queue + unordered_set

```cpp
class Logger {
private:
    std::queue<std::pair<int, std::string>> logs;
    std::unordered_set<std::string> messages;

public:
    Logger() {
        
    }
    
    bool shouldPrintMessage(int timestamp, string message) {
        while (!logs.empty() && timestamp - logs.front().first >= 10) {
            messages.erase(logs.front().second);
            logs.pop();
        }

        if (messages.count(message)) {
            return false;
        }

        messages.insert(message);
        logs.push({timestamp, message});
        return true;
    }
};

/**
 * Your Logger object will be instantiated and called as such:
 * Logger* obj = new Logger();
 * bool param_1 = obj->shouldPrintMessage(timestamp,message);
 */
```

### [720. Longest Word in Dictionary](https://leetcode.com/problems/longest-word-in-dictionary/)

#### tag - 好题，有很多种 solution 可以解决，可以一步一步优化

#### 普通版，top down

```cpp
class Solution {
public:
    string longestWord(vector<string>& words) {
        // edge case
        if (words.empty()) {
            return "";
        }

        const int n = words.size();

        std::unordered_set<std::string> wordSet(words.begin(), words.end());

        std::sort(words.begin(), words.end(), [](const auto& a, const auto& b) {
            if (a.size() == b.size()) {
                return a > b;
            }

            return a.size() < b.size();
        });

        for (int i = n - 1; i >= 0; --i) {
            auto& word = words[i];
            auto size = word.size();

            while (--size) {
                if (!wordSet.count(word.substr(0, size))) {
                    break;
                }
            }

            if (size == 0) {
                return word;
            }
        }

        return "";
    }
};
```

#### 优化版，bottom up

```cpp
class Solution {
public:
    string longestWord(vector<string>& words) {
        // edge case
        if (words.empty()) {
            return "";
        }

        std::sort(words.begin(), words.end());

        std::unordered_set<std::string> validWords;
        validWords.insert("");
        std::string res;

        for (const auto& word : words) {
            if (!validWords.count(word.substr(0, word.size() - 1))) {
                continue;
            }

            validWords.insert(word);
            if (word.size() > res.size() || (word.size() == res.size() && word < res)) {
                res = word;
            }
        }

        return res;
    }
};
```

#### TrieNode + backtrack

```cpp
class Solution {
private:
    struct TrieNode {
        std::vector<TrieNode*> children = std::vector<TrieNode*>(26, nullptr);
        bool isEnd = false;
    };

    TrieNode* root;

    void insert(const std::string& word) {
        auto node = root;

        for (const auto ch : word) {
            int index = ch - 'a';

            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->isEnd = true;
    }

    void backtrack(TrieNode* root, std::string& path, std::string& res) {
        // collect result
        if (path.size() > res.size() || (path.size() == res.size() && path < res)) {
            res = path;
        }

        for (int i = 0; i < 26; ++i) {
            auto child = root->children[i];

            if (!child || !child->isEnd) {
                continue;
            }

            // make decision
            path.push_back('a' + i);

            backtrack(child, path, res);

            // cancel decision
            path.pop_back();
        }
    }

public:
    string longestWord(vector<string>& words) {
        // edge case
        if (words.empty()) {
            return "";
        }

        root = new TrieNode();

        for (const auto& word : words) {
            insert(word);
        }

        std::string path;
        std::string res;

        backtrack(root, path, res);

        return res;
    }
};
```

### [1347. Minimum Number of Steps to Make Two Strings Anagram](https://leetcode.com/problems/minimum-number-of-steps-to-make-two-strings-anagram/)

#### tag - 自己写个例子推导一下就懂了

```cpp
class Solution {
public:
    int minSteps(string s, string t) {
        // edge case
        if (s.empty() || s.size() != t.size()) {
            return -1;
        }

        std::vector<int> freq(26, 0);

        for (const auto ch : s) {
            ++freq[ch - 'a'];
        }

        for (const auto ch : t) {
            --freq[ch - 'a'];
        }

        int positiveNum = 0;
        int negativeNum = 0;

        for (const auto count : freq) {
            if (count >= 0) {
                positiveNum += count;
            } else {
                negativeNum += count;
            }
        }

        return std::max(positiveNum, -negativeNum);
    }
};

/*
s = "leetcode", t = "practice"

s
l:1
e:3
t:1
c:1
o:1
d:1

1+2+0+1+1
-1

t
l:0
e:1
t:1
c:2
o:0
d:0
p:1
r:1
a:1
i:1
*/
```

### [2262. Total Appeal of A String](https://leetcode.com/problems/total-appeal-of-a-string/)

#### tag - 自己举个例子，然后推导下就知道需要用 dp 了

#### 一维 dp，O(n^3)，TLE

```cpp
class Solution {
public:
    long long appealSum(string s) {
        // edge case
        if (s.size() <= 1) {
            return s.size();
        }

        const int n = s.size();

        // define dp table
        // dp[i] represents total appeal of all of its substrings of s[0...i - 1]
        std::vector<long long> dp(n + 1, 0);
        
        // initialize dp table
        dp[1] = 1;

        for (int i = 2; i <= n; ++i) {
            long long newSum = 0;

            for (int j = 0; j < i; ++j) {
                auto substring = s.substr(j, i - j);
                std::vector<int> freq(26, 0);

                for (const auto ch : substring) {
                    ++freq[ch - 'a'];
                }

                for (const auto count : freq) {
                    if (count == 0) {
                        continue;
                    }

                    ++newSum;
                }
            }

            dp[i] = dp[i - 1] + newSum;
        }

        return dp[n];
    }
};

/*
"a",    "b",    "b",    "c",    "a"
1,      1,      1,      1,      1

"ab",   "bb",   "bc",   "ca"
2,      1,      2,      2

"abb",  "bbc",  "bca"
2,      2,      3

"abbc", "bbca"
3,      3

"abbca"
3

"a": 1
"ab": 1 + 3
"abb": 1 + 3 + 4
"abbc": 1 + 3 + 4 + 8
"abbca": 1 + 3 + 4 + 8 + 12 = 28
*/
```

#### 一维 dp，O(n^2)，TLE

```cpp
class Solution {
public:
    long long appealSum(string s) {
        // edge case
        if (s.size() <= 1) {
            return s.size();
        }

        const int n = s.size();

        // define dp table
        // dp[i] represents total appeal of all of its substrings of s[0...i - 1]
        std::vector<long long> dp(n + 1, 0);
        
        // initialize dp table
        dp[1] = 1;

        for (int i = 2; i <= n; ++i) {
            long long newSum = 0;
            int distinct = 0;
            std::vector<int> freq(26, 0);

            for (int j = i - 1; j >= 0; --j) {
                if (++freq[s[j] - 'a'] == 1) {
                    ++distinct;
                }

                newSum += distinct;
            }

            dp[i] = dp[i - 1] + newSum;
        }

        return dp[n];
    }
};

/*
"a",    "b",    "b",    "c",    "a"
1,      1,      1,      1,      1

"ab",   "bb",   "bc",   "ca"
2,      1,      2,      2

"abb",  "bbc",  "bca"
2,      2,      3

"abbc", "bbca"
3,      3

"abbca"
3

"a": 1
"ab": 1 + 3
"abb": 1 + 3 + 4
"abbc": 1 + 3 + 4 + 8
"abbca": 1 + 3 + 4 + 8 + 12 = 28
*/
```

#### 一维 dp，O(n)

```cpp

```

### [31. Next Permutation](https://leetcode.com/problems/next-permutation/)

#### tag - 超难的题目，值得重复做

```cpp

```

### [287. Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/)

#### tag - 思路太难想了，直接背吧，需要多做几遍

#### binary search + 鸽巢原理（Pigeonhole Principle）

```cpp
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // edge case
        if (nums.size() <= 1) {
            return -1;
        }

        const int n = nums.size() - 1;

        int left = 0;
        int right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;

            int count = 0;
            for (const auto num : nums) {
                if (num <= mid) {
                    ++count;
                }
            }

            if (count > mid) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    }
};
```

### [58. Length of Last Word](https://leetcode.com/problems/length-of-last-word/)

```cpp
class Solution {
public:
    int lengthOfLastWord(string s) {
        // edge case
        if (s.empty()) {
            return 0;
        }

        const int n = s.size();
        int res = 0;
        int i = n - 1;

        while (i >= 0 && std::isspace(s[i])) {
            --i;
        }

        while (i >= 0 && std::isalpha(s[i])) {
            --i;
            ++res;
        }

        return res;
    }
};
```

### [1672. Richest Customer Wealth](https://leetcode.com/problems/richest-customer-wealth/)

```cpp
class Solution {
public:
    int maximumWealth(vector<vector<int>>& accounts) {
        // edge case
        if (accounts.empty() || accounts[0].empty()) {
            return 0;
        }

        int res = 0;

        for (const auto& account : accounts) {
            int sum = std::accumulate(account.begin(), account.end(), 0);
            res = std::max(res, sum);
        }

        return res;
    }
};
```

### [50. Pow(x, n)](https://leetcode.com/problems/powx-n/)

#### tag - recursive fastpow 的方法要掌握

#### stack-overflow

```cpp
class Solution {
public:
    double myPow(double x, int n) {
        // base case
        if (n == 0) {
            return 1.0;
        } else if (n > 0) {
            return x * myPow(x, n - 1);
        } else {
            return 1 / x * myPow(x, n + 1);
        }
    }
};
```

#### TLE

```cpp
class Solution {
public:
    double myPow(double x, int n) {
        double res = 1.0;

        if (n == 0 || x == 1) {
            return res;
        } else if (n > 0) {
            while (n--) {
                res *= x;
            }

            return res;
        } else {
            while (n++) {
                res /= x;
            }

            return res;
        }
    }
};
```

#### recursive fastpow

```cpp
class Solution {
private:
    double fastPow(double x, long long power) {
        // base case
        if (power == 0) {
            return 1.0;
        }

        double half = fastPow(x, power / 2);

        if (power % 2 == 0) {
            return half * half;
        } else {
            return half * half * x;
        }
    }

public:
    double myPow(double x, int n) {
        long long power = n;

        if (power < 0) {
            return 1 / fastPow(x, -power);
        }

        return fastPow(x, power);
    }
};
```

### [234. Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/)

#### time complexity: O(n), space complexity: O(n)

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        // edge case
        if (!head) {
            return true;
        }

        std::string str;
        int size = 0;
        auto cur = head;
        while (cur) {
            ++size;
            str.push_back(cur->val + '0');
            cur = cur->next;
        }

        auto reverseStr = str;

        std::reverse(reverseStr.begin(), reverseStr.end());

        return str == reverseStr;
    }
};
```

#### time complexity: O(n), space complexity: O(1)

```cpp

```

### [7. Reverse Integer](https://leetcode.com/problems/reverse-integer/)

#### time complexity: O(n), space complexity: O(n)

```cpp
class Solution {
public:
    int reverse(int x) {
        if (x == INT_MIN) {
            return 0;
        }

        int sign = 1;

        if (x < 0) {
            sign = -1;
            x = -x;
        }

        auto str = std::to_string(x);
        std::reverse(str.begin(), str.end());
        
        if (str.size() == 10 && str > "2147483647") {
            return 0;
        }

        return std::stoi(str) * sign;
    }
};
```

#### time complexity: O(n), space complexity: O(1)

```cpp

```

### [643. Maximum Average Subarray I](https://leetcode.com/problems/maximum-average-subarray-i/)

#### tag - 经典的固定窗口长度滑动窗口题目

```cpp
class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        // edge case
        if (nums.empty() || k < 1 || k > nums.size()) {
            return 0;
        }

        const int n = nums.size();

        int windowSum = 0;

        // [left, right)
        int left = 0;
        int right = k;

        for (int i = 0; i < k; ++i) {
            windowSum += nums[i];
        }

        int maxSum = windowSum;

        while (right < n) {
            windowSum -= nums[left++];
            windowSum += nums[right++];

            maxSum = std::max(maxSum, windowSum);
        }

        return (double)maxSum / k;
    }
};
```

### [35. Search Insert Position](https://leetcode.com/problems/search-insert-position/)

#### tag - 二分太难了，还是需要多做多练习才能掌握

```cpp
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        // edge case
        if (nums.empty()) {
            return -1;
        }

        const int n = nums.size();

        // [left, right)
        int left = 0;
        int right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target) {
                return mid;
            } else if (nums[mid] > target) {
                right = mid;
            } else /*if (nums[mid] < target)*/ {
                left = mid + 1;
            }
        }

        return left;
    }
};
```

### [362. Design Hit Counter](https://leetcode.com/problems/design-hit-counter/)

#### queue

```cpp
class HitCounter {
private:
    std::queue<int> q;

public:
    HitCounter() {
        
    }
    
    void hit(int timestamp) {
        q.push(timestamp);
    }
    
    int getHits(int timestamp) {
        while (!q.empty() && timestamp - q.front() >= 300) {
            q.pop();
        }

        return q.size();
    }
};

/**
 * Your HitCounter object will be instantiated and called as such:
 * HitCounter* obj = new HitCounter();
 * obj->hit(timestamp);
 * int param_2 = obj->getHits(timestamp);
 */
```

#### queue + count

```cpp
class HitCounter {
private:
    std::queue<std::pair<int, int>> q;
    int count = 0;

    void removeExpiredHits(int timestamp) {
        while (!q.empty() && timestamp - q.front().first >= 300) {
            count -= q.front().second;
            q.pop();
        }
    }

public:
    HitCounter() {
        
    }
    
    void hit(int timestamp) {
        removeExpiredHits(timestamp);

        ++count;

        if (!q.empty() && timestamp == q.back().first) {
            ++q.back().second;
            return;
        }

        q.push({timestamp, 1});
    }
    
    int getHits(int timestamp) {
        removeExpiredHits(timestamp);

        return count;
    }
};

/**
 * Your HitCounter object will be instantiated and called as such:
 * HitCounter* obj = new HitCounter();
 * obj->hit(timestamp);
 * int param_2 = obj->getHits(timestamp);
 */
```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```

### []()

```cpp

```