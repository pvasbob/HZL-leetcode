// Independent LeetCode submissions. See build_interview_editions.py for extraction.

// LC 5
class Solution {
public:
    string longestPalindrome(string s) {
        int start = 0, length = 0;
        auto expand = [&](int left, int right) {
            while (left >= 0 && right < int(s.size()) && s[left] == s[right]) {
                --left;
                ++right;
            }
            if (right - left - 1 > length) {
                start = left + 1;
                length = right - left - 1;
            }
        };
        for (int i = 0; i < int(s.size()); ++i) {
            expand(i, i);
            expand(i, i + 1);
        }
        return s.substr(start, length);
    }
};

// LC 28
class Solution {
public:
    int strStr(string haystack, string needle) {
        int n = haystack.size(), m = needle.size();
        for (int i = 0; i + m <= n; ++i) {
            int j = 0;
            while (j < m && haystack[i + j] == needle[j]) ++j;
            if (j == m) return i;
        }
        return -1;
    }
};

// LC 54
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int top = 0, bottom = int(matrix.size()) - 1;
        int left = 0, right = int(matrix[0].size()) - 1;
        vector<int> result;
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; ++c)
                result.push_back(matrix[top][c]);
            ++top;
            for (int r = top; r <= bottom; ++r)
                result.push_back(matrix[r][right]);
            --right;
            if (top <= bottom) {
                for (int c = right; c >= left; --c)
                    result.push_back(matrix[bottom][c]);
                --bottom;
            }
            if (left <= right) {
                for (int r = bottom; r >= top; --r)
                    result.push_back(matrix[r][left]);
                ++left;
            }
        }
        return result;
    }
};

// LC 62
class Solution {
public:
    int uniquePaths(int m, int n) {
        if (m < n) swap(m, n);
        vector<int> dp(n, 1);
        for (int r = 1; r < m; ++r)
            for (int c = 1; c < n; ++c)
                dp[c] += dp[c - 1];
        return dp.back();
    }
};

// LC 89
class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> order{0};
        order.reserve(1 << n);
        for (int bit = 0; bit < n; ++bit)
            for (int i = int(order.size()) - 1; i >= 0; --i)
                order.push_back(order[i] | (1 << bit));
        return order;
    }
};

// LC 94
class Solution {
    void inorder(TreeNode* node, vector<int>& values) {
        if (!node) return;
        inorder(node->left, values);
        values.push_back(node->val);
        inorder(node->right, values);
    }

public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> values;
        inorder(root, values);
        return values;
    }
};

// LC 96
class Solution {
public:
    int numTrees(int n) {
        vector<int> ways(n + 1);
        ways[0] = 1;
        for (int size = 1; size <= n; ++size)
            for (int left = 0; left < size; ++left)
                ways[size] += ways[left] * ways[size - 1 - left];
        return ways[n];
    }
};

// LC 116
class Solution {
public:
    Node* connect(Node* root) {
        if (!root) return nullptr;
        queue<Node*> level;
        level.push(root);
        while (!level.empty()) {
            int count = level.size();
            Node* previous = nullptr;
            while (count-- > 0) {
                Node* node = level.front();
                level.pop();
                if (previous) previous->next = node;
                previous = node;
                if (node->left) level.push(node->left);
                if (node->right) level.push(node->right);
            }
            previous->next = nullptr;
        }
        return root;
    }
};

// LC 137
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        unsigned result = 0;
        for (int bit = 0; bit < 32; ++bit) {
            int count = 0;
            for (unsigned value : nums)
                count += (value >> bit) & 1u;
            if (count % 3 != 0) result |= 1u << bit;
        }
        return static_cast<int>(result);
    }
};

// LC 144
class Solution {
    void preorder(TreeNode* node, vector<int>& values) {
        if (!node) return;
        values.push_back(node->val);
        preorder(node->left, values);
        preorder(node->right, values);
    }

public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> values;
        preorder(root, values);
        return values;
    }
};

// LC 145
class Solution {
    void postorder(TreeNode* node, vector<int>& values) {
        if (!node) return;
        postorder(node->left, values);
        postorder(node->right, values);
        values.push_back(node->val);
    }

public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> values;
        postorder(root, values);
        return values;
    }
};

// LC 148
class Solution {
    ListNode* merge(ListNode* a, ListNode* b) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (a && b) {
            if (a->val <= b->val) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }
            tail = tail->next;
        }
        tail->next = a ? a : b;
        return dummy.next;
    }

public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* right = slow->next;
        slow->next = nullptr;
        return merge(sortList(head), sortList(right));
    }
};

// LC 215
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        auto kth = nums.end() - k;
        nth_element(nums.begin(), kth, nums.end());
        return *kth;
    }
};

// LC 279
class Solution {
public:
    int numSquares(int n) {
        vector<int> dp(n + 1, n);
        dp[0] = 0;
        for (int sum = 1; sum <= n; ++sum)
            for (int root = 1; root * root <= sum; ++root)
                dp[sum] = min(dp[sum], 1 + dp[sum - root * root]);
        return dp[n];
    }
};

// LC 326
class Solution {
public:
    bool isPowerOfThree(int n) {
        if (n <= 0) return false;
        while (n % 3 == 0) n /= 3;
        return n == 1;
    }
};

// LC 406
class Solution {
public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        sort(people.begin(), people.end(),
             [](const auto& a, const auto& b) {
                 if (a[0] == b[0]) return a[1] < b[1];
                 return a[0] > b[0];
             });
        vector<vector<int>> line;
        line.reserve(people.size());
        for (const auto& person : people)
            line.insert(line.begin() + person[1], person);
        return line;
    }
};

// LC 526
class Solution {
    int count(int position, int n, vector<bool>& used) {
        if (position > n) return 1;
        int ways = 0;
        for (int value = 1; value <= n; ++value) {
            if (used[value]) continue;
            if (value % position && position % value) continue;
            used[value] = true;
            ways += count(position + 1, n, used);
            used[value] = false;
        }
        return ways;
    }

public:
    int countArrangement(int n) {
        vector<bool> used(n + 1);
        return count(1, n, used);
    }
};

// LC 572
class Solution {
    bool same(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;
        return a->val == b->val && same(a->left, b->left)
               && same(a->right, b->right);
    }

public:
    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        if (!root) return false;
        return same(root, subRoot) || isSubtree(root->left, subRoot)
               || isSubtree(root->right, subRoot);
    }
};

// LC 647
class Solution {
public:
    int countSubstrings(string s) {
        int n = s.size(), total = 0;
        for (int center = 0; center < n; ++center) {
            for (int parity = 0; parity < 2; ++parity) {
                int left = center, right = center + parity;
                while (left >= 0 && right < n && s[left] == s[right]) {
                    ++total;
                    --left;
                    ++right;
                }
            }
        }
        return total;
    }
};

// LC 767
class Solution {
public:
    string reorganizeString(string s) {
        array<int, 26> count{};
        for (char ch : s) ++count[ch - 'a'];
        priority_queue<pair<int, char>> heap;
        for (int i = 0; i < 26; ++i)
            if (count[i]) heap.emplace(count[i], 'a' + i);
        string result;
        result.reserve(s.size());
        pair<int, char> previous{0, 'a'};
        while (!heap.empty()) {
            auto [remaining, ch] = heap.top();
            heap.pop();
            result += ch;
            if (previous.first) heap.push(previous);
            previous = {remaining - 1, ch};
        }
        return previous.first ? "" : result;
    }
};

// LC 1442
class Solution {
public:
    int countTriplets(vector<int>& arr) {
        int total = 0;
        for (int i = 0; i < int(arr.size()); ++i) {
            int value = arr[i];
            for (int k = i + 1; k < int(arr.size()); ++k) {
                value ^= arr[k];
                if (value == 0) total += k - i;
            }
        }
        return total;
    }
};

// LC 2233
class Solution {
public:
    int maximumProduct(vector<int>& nums, int k) {
        greater<int> smallerFirst;
        make_heap(nums.begin(), nums.end(), smallerFirst);
        while (k-- > 0) {
            pop_heap(nums.begin(), nums.end(), smallerFirst);
            ++nums.back();
            push_heap(nums.begin(), nums.end(), smallerFirst);
        }
        long long result = 1;
        constexpr int mod = 1'000'000'007;
        for (int value : nums)
            result = result * value % mod;
        return result;
    }
};

// LC 2336
class SmallestInfiniteSet {
    int next = 1;
    set<int> restored;

public:
    int popSmallest() {
        if (restored.empty()) return next++;
        auto smallest = restored.begin();
        int value = *smallest;
        restored.erase(smallest);
        return value;
    }

    void addBack(int num) {
        if (num < next) restored.insert(num);
    }
};

// LC 2597
class Solution {
    int count(const vector<int>& nums, int k, int i,
              unordered_map<int, int>& used) {
        if (i == int(nums.size())) return 1;
        int ways = count(nums, k, i + 1, used);
        int value = nums[i];
        if (!used.contains(value - k) && !used.contains(value + k)) {
            ++used[value];
            ways += count(nums, k, i + 1, used);
            if (--used[value] == 0) used.erase(value);
        }
        return ways;
    }

public:
    int beautifulSubsets(vector<int>& nums, int k) {
        unordered_map<int, int> used;
        return count(nums, k, 0, used) - 1;
    }
};

// LC 138
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        unordered_map<Node*, Node*> copy;
        for (Node* node = head; node; node = node->next)
            copy[node] = new Node(node->val);
        for (Node* node = head; node; node = node->next) {
            copy[node]->next = node->next ? copy[node->next] : nullptr;
            copy[node]->random = node->random ? copy[node->random] : nullptr;
        }
        return copy[head];
    }
};

// LC 253
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        priority_queue<int, vector<int>, greater<int>> ends;
        for (const auto& interval : intervals) {
            if (!ends.empty() && ends.top() <= interval[0]) ends.pop();
            ends.push(interval[1]);
        }
        return ends.size();
    }
};

// LC 399
class Solution {
    using Graph = unordered_map<string, vector<pair<string, double>>>;

    double ratio(const Graph& graph, const string& start,
                 const string& target) {
        if (!graph.contains(start) || !graph.contains(target)) return -1.0;
        queue<pair<string, double>> pending;
        unordered_set<string> visited{start};
        pending.emplace(start, 1.0);
        while (!pending.empty()) {
            auto [node, product] = pending.front();
            pending.pop();
            if (node == target) return product;
            for (const auto& [neighbor, edge] : graph.at(node))
                if (visited.insert(neighbor).second)
                    pending.emplace(neighbor, product * edge);
        }
        return -1.0;
    }

public:
    vector<double> calcEquation(vector<vector<string>>& equations,
                                vector<double>& values,
                                vector<vector<string>>& queries) {
        Graph graph;
        for (int i = 0; i < int(equations.size()); ++i) {
            const string& a = equations[i][0];
            const string& b = equations[i][1];
            graph[a].emplace_back(b, values[i]);
            graph[b].emplace_back(a, 1.0 / values[i]);
        }
        vector<double> result;
        for (const auto& query : queries)
            result.push_back(ratio(graph, query[0], query[1]));
        return result;
    }
};

// LC 621
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        array<int, 26> count{};
        for (char task : tasks) ++count[task - 'A'];
        priority_queue<int> ready;
        for (int left : count)
            if (left) ready.push(left);

        queue<pair<int, int>> cooling;
        int time = 0;
        while (!ready.empty() || !cooling.empty()) {
            if (ready.empty()) time = max(time, cooling.front().first);
            if (!cooling.empty() && cooling.front().first <= time) {
                ready.push(cooling.front().second);
                cooling.pop();
            }
            int left = ready.top();
            ready.pop();
            ++time;
            if (left > 1) cooling.emplace(time + n, left - 1);
        }
        return time;
    }
};

// LC 981
class TimeMap {
    unordered_map<string, vector<pair<int, string>>> history;

public:
    void set(string key, string value, int timestamp) {
        history[key].emplace_back(timestamp, move(value));
    }

    string get(string key, int timestamp) {
        auto found = history.find(key);
        if (found == history.end()) return "";
        const auto& entries = found->second;
        auto next = upper_bound(entries.begin(), entries.end(), timestamp,
            [](int time, const auto& entry) { return time < entry.first; });
        return next == entries.begin() ? "" : prev(next)->second;
    }
};

// LC 1353
class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());
        priority_queue<int, vector<int>, greater<int>> ends;
        int attended = 0, day = 0, next = 0;
        int n = events.size();
        while (next < n || !ends.empty()) {
            if (ends.empty()) day = max(day, events[next][0]);
            while (next < n && events[next][0] <= day)
                ends.push(events[next++][1]);
            while (!ends.empty() && ends.top() < day) ends.pop();
            if (!ends.empty()) {
                ends.pop();
                ++attended;
                ++day;
            }
        }
        return attended;
    }
};

// LC 1415
class Solution {
    bool search(int n, int& k, string& word) {
        if (int(word.size()) == n) return --k == 0;
        for (char ch = 'a'; ch <= 'c'; ++ch) {
            if (!word.empty() && word.back() == ch) continue;
            word.push_back(ch);
            if (search(n, k, word)) return true;
            word.pop_back();
        }
        return false;
    }

public:
    string getHappyString(int n, int k) {
        string word;
        search(n, k, word);
        return word;
    }
};

// LC 1823
class Solution {
public:
    int findTheWinner(int n, int k) {
        queue<int> players;
        for (int i = 1; i <= n; ++i) players.push(i);
        while (players.size() > 1) {
            int skip = (k - 1) % players.size();
            for (int i = 0; i < skip; ++i) {
                players.push(players.front());
                players.pop();
            }
            players.pop();
        }
        return players.front();
    }
};

// LC 1863
class Solution {
    int sum(const vector<int>& nums, int index, int current) {
        if (index == int(nums.size())) return current;
        return sum(nums, index + 1, current)
               + sum(nums, index + 1, current ^ nums[index]);
    }

public:
    int subsetXORSum(vector<int>& nums) {
        return sum(nums, 0, 0);
    }
};

// LC 1980
class Solution {
public:
    string findDifferentBinaryString(vector<string>& nums) {
        unordered_set<int> present;
        for (const string& bits : nums) {
            int value = 0;
            for (char bit : bits) value = 2 * value + (bit - '0');
            present.insert(value);
        }
        int missing = 0;
        while (present.contains(missing)) ++missing;
        int n = nums.size();
        string answer(n, '0');
        for (int i = n - 1; i >= 0; --i) {
            answer[i] += missing % 2;
            missing /= 2;
        }
        return answer;
    }
};
