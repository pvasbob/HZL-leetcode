# Additional Easy and Medium problems

These entries fill the open slots in the 12 interview editions. Difficulty follows the LeetCode problem catalog. Statements, constraints, and baseline C++ code are adapted from the linked Doocs reference. See [license](../docs/REFERENCE_LICENSE.txt).

## LC 247 — Strobogrammatic Number II (Medium)

[LeetCode](https://leetcode.com/problems/strobogrammatic-number-ii/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0200-0299/0247.Strobogrammatic%20Number%20II)

### Problem description

Return all strings representing n-digit strobogrammatic numbers. Rotating such a number 180 degrees leaves it unchanged. Leading zeroes are forbidden except for zero itself. Return the results in any order.

### Constraints

- 1 <= n <= 14

### C++20 solution

```cpp
class Solution {
public:
    const vector<pair<char, char>> pairs = {{'1', '1'}, {'8', '8'}, {'6', '9'}, {'9', '6'}};

    vector<string> findStrobogrammatic(int n) {
        function<vector<string>(int)> dfs = [&](int u) {
            if (u == 0) return vector<string>{""};
            if (u == 1) return vector<string>{"0", "1", "8"};
            vector<string> ans;
            for (auto& v : dfs(u - 2)) {
                for (auto& [l, r] : pairs) ans.push_back(l + v + r);
                if (u != n) ans.push_back('0' + v + '0');
            }
            return ans;
        };
        return dfs(n);
    }
};
```

## LC 254 — Factor Combinations (Medium)

[LeetCode](https://leetcode.com/problems/factor-combinations/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0200-0299/0254.Factor%20Combinations)

### Problem description

Return every distinct way to write n as a product of two or more integers from 2 through n - 1. Treat reorderings as the same factorization. Return the combinations in any order.

### Constraints

- 1 <= n <= 10^7

### C++20 solution

```cpp
class Solution {
public:
    vector<vector<int>> getFactors(int n) {
        vector<int> t;
        vector<vector<int>> ans;
        function<void(int, int)> dfs = [&](int n, int i) {
            if (t.size()) {
                vector<int> cp = t;
                cp.emplace_back(n);
                ans.emplace_back(cp);
            }
            for (int j = i; j <= n / j; ++j) {
                if (n % j == 0) {
                    t.emplace_back(j);
                    dfs(n / j, j);
                    t.pop_back();
                }
            }
        };
        dfs(n, 2);
        return ans;
    }
};
```

## LC 267 — Palindrome Permutation II (Medium)

[LeetCode](https://leetcode.com/problems/palindrome-permutation-ii/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0200-0299/0267.Palindrome%20Permutation%20II)

### Problem description

Return all distinct permutations of s that are palindromes. Return an empty list when no permutation works. The order of results is arbitrary.

### Constraints

- 1 <= s.length <= 16
- s consists of only lowercase English letters.

### C++20 solution

```cpp
class Solution {
public:
    int n;
    vector<string> ans;
    unordered_map<char, int> cnt;

    vector<string> generatePalindromes(string s) {
        n = s.size();
        for (char c : s) ++cnt[c];
        string mid = "";
        for (auto& [k, v] : cnt) {
            if (v & 1) {
                if (mid != "") {
                    return ans;
                }
                mid += k;
            }
        }
        dfs(mid);
        return ans;
    }

    void dfs(string t) {
        if (t.size() == n) {
            ans.push_back(t);
            return;
        }
        for (auto& [k, v] : cnt) {
            if (v > 1) {
                v -= 2;
                dfs(k + t + k);
                v += 2;
            }
        }
    }
};
```

## LC 291 — Word Pattern II (Medium)

[LeetCode](https://leetcode.com/problems/word-pattern-ii/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0200-0299/0291.Word%20Pattern%20II)

### Problem description

Determine whether pattern matches all of s. Assign each distinct pattern letter a distinct nonempty substring, then concatenate the assignments in pattern order. A repeated letter must use the same substring every time.

### Constraints

- 1 <= pattern.length, s.length <= 20
- pattern and s consist of only lowercase English letters.

### C++20 solution

```cpp
class Solution {
public:
    bool wordPatternMatch(string pattern, string s) {
        unordered_set<string> vis;
        unordered_map<char, string> d;
        return dfs(0, 0, pattern, s, vis, d);
    }

    bool dfs(int i, int j, string& p, string& s, unordered_set<string>& vis, unordered_map<char, string>& d) {
        int m = p.size(), n = s.size();
        if (i == m && j == n) return true;
        if (i == m || j == n || m - i > n - j) return false;
        char c = p[i];
        for (int k = j + 1; k <= n; ++k) {
            string t = s.substr(j, k - j);
            if (d.count(c) && d[c] == t) {
                if (dfs(i + 1, k, p, s, vis, d)) return true;
            }
            if (!d.count(c) && !vis.count(t)) {
                d[c] = t;
                vis.insert(t);
                if (dfs(i + 1, k, p, s, vis, d)) return true;
                vis.erase(t);
                d.erase(c);
            }
        }
        return false;
    }
};
```

## LC 320 — Generalized Abbreviation (Medium)

[LeetCode](https://leetcode.com/problems/generalized-abbreviation/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0300-0399/0320.Generalized%20Abbreviation)

### Problem description

Return all generalized abbreviations of word. Replace any collection of disjoint, non-adjacent substrings by their decimal lengths. Unselected letters remain in order. Results may be returned in any order.

### Constraints

- 1 <= word.length <= 15
- word consists of only lowercase English letters.

### C++20 solution

```cpp
class Solution {
    void search(const string& word, int i, int skipped,
                string& current, vector<string>& result) {
        int length = current.size();
        if (i == int(word.size())) {
            if (skipped) current += to_string(skipped);
            result.push_back(current);
        } else {
            search(word, i + 1, skipped + 1, current, result);
            if (skipped) current += to_string(skipped);
            current.push_back(word[i]);
            search(word, i + 1, 0, current, result);
        }
        current.resize(length);
    }

public:
    vector<string> generateAbbreviations(string word) {
        vector<string> result;
        string current;
        search(word, 0, 0, current, result);
        return result;
    }
};
```

## LC 374 — Guess Number Higher or Lower (Easy)

[LeetCode](https://leetcode.com/problems/guess-number-higher-or-lower/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0300-0399/0374.Guess%20Number%20Higher%20or%20Lower)

### Problem description

Find the hidden integer in [1, n]. The judge's guess(x) returns -1 when x is above the hidden number, 1 when x is below it, and 0 for a match.

### Constraints

- 1 <= n <= 2^31 - 1
- 1 <= pick <= n

### C++20 solution

```cpp
class Solution {
public:
    int guessNumber(int n) {
        int left = 1, right = n;
        while (left < right) {
            int mid = left + ((right - left) >> 1);
            if (guess(mid) <= 0) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        return left;
    }
};
```

## LC 401 — Binary Watch (Easy)

[LeetCode](https://leetcode.com/problems/binary-watch/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0400-0499/0401.Binary%20Watch)

### Problem description

A binary watch uses four LEDs to encode an hour from 0 to 11 and six to encode minutes from 0 to 59. Return every valid time with exactly turnedOn lit LEDs, in any order. Format each time as h:mm with no leading zero on the hour.

### Constraints

- 0 <= turnedOn <= 10

### C++20 solution

```cpp
class Solution {
public:
    vector<string> readBinaryWatch(int turnedOn) {
        vector<string> ans;
        for (int i = 0; i < 12; ++i) {
            for (int j = 0; j < 60; ++j) {
                if (popcount(unsigned(i)) + popcount(unsigned(j)) == turnedOn) {
                    ans.push_back(to_string(i) + ":" + (j < 10 ? "0" : "") + to_string(j));
                }
            }
        }
        return ans;
    }
};
```

## LC 405 — Convert a Number to Hexadecimal (Easy)

[LeetCode](https://leetcode.com/problems/convert-a-number-to-hexadecimal/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0400-0499/0405.Convert%20a%20Number%20to%20Hexadecimal)

### Problem description

Return the lowercase hexadecimal representation of a signed 32-bit integer. Use its 32-bit two's complement representation for negative inputs. Omit leading zeroes except for zero itself. Implement the conversion without a built-in hexadecimal converter.

### Constraints

- -2^31 <= num <= 2^31 - 1

### C++20 solution

```cpp
class Solution {
public:
    string toHex(int num) {
        if (num == 0) return "0";
        string s = "";
        for (int i = 7; i >= 0; --i) {
            int x = (uint32_t(num) >> (4 * i)) & 0xf;
            if (s.size() > 0 || x != 0) {
                char c = x < 10 ? (char) (x + '0') : (char) (x - 10 + 'a');
                s += c;
            }
        }
        return s;
    }
};
```

## LC 463 — Island Perimeter (Easy)

[LeetCode](https://leetcode.com/problems/island-perimeter/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0400-0499/0463.Island%20Perimeter)

### Problem description

Return the perimeter of the single 4-connected island in a rectangular grid of 1s (land) and 0s (water). Cells outside the grid are water, and the island has no lakes.

### Constraints

- row == grid.length
- col == grid[i].length
- 1 <= row, col <= 100
- grid[i][j] is 0 or 1.
- There is exactly one island in grid.

### C++20 solution

```cpp
class Solution {
public:
    int islandPerimeter(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int ans = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 1) {
                    ans += 4;
                    if (i < m - 1 && grid[i + 1][j] == 1) ans -= 2;
                    if (j < n - 1 && grid[i][j + 1] == 1) ans -= 2;
                }
            }
        }
        return ans;
    }
};
```

## LC 509 — Fibonacci Number (Easy)

[LeetCode](https://leetcode.com/problems/fibonacci-number/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0500-0599/0509.Fibonacci%20Number)

### Problem description

Return Fibonacci number F(n), where F(0) = 0, F(1) = 1, and F(i) = F(i - 1) + F(i - 2) for i >= 2.

### Constraints

- 0 <= n <= 30

### C++20 solution

```cpp
class Solution {
public:
    int fib(int n) {
        int a = 0, b = 1;
        while (n--) {
            int c = a + b;
            a = b;
            b = c;
        }
        return a;
    }
};
```

## LC 515 — Find Largest Value in Each Tree Row (Medium)

[LeetCode](https://leetcode.com/problems/find-largest-value-in-each-tree-row/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0500-0599/0515.Find%20Largest%20Value%20in%20Each%20Tree%20Row)

### Problem description

Return the largest node value on each level of a binary tree, from the root level downward. Return an empty array for an empty tree.

### Constraints

- The number of nodes in the tree will be in the range [0, 10^4].
- -2^31 <= Node.val <= 2^31 - 1

### C++20 solution

```cpp
class Solution {
public:
    vector<int> largestValues(TreeNode* root) {
        vector<int> ans;
        if (!root) {
            return ans;
        }
        queue<TreeNode*> q{{root}};
        while (q.size()) {
            int x = INT_MIN;
            for (int i = q.size(); i; --i) {
                TreeNode* node = q.front();
                q.pop();
                x = max(x, node->val);
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }
            ans.push_back(x);
        }
        return ans;
    }
};
```

## LC 643 — Maximum Average Subarray I (Easy)

[LeetCode](https://leetcode.com/problems/maximum-average-subarray-i/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0600-0699/0643.Maximum%20Average%20Subarray%20I)

### Problem description

Return the greatest average among contiguous subarrays of exactly k elements. Answers within 10^-5 of the true value are accepted.

### Constraints

- n == nums.length
- 1 <= k <= n <= 10^5
- -10^4 <= nums[i] <= 10^4

### C++20 solution

```cpp
class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int s = accumulate(nums.begin(), nums.begin() + k, 0);
        int ans = s;
        for (int i = k; i < nums.size(); ++i) {
            s += nums[i] - nums[i - k];
            ans = max(ans, s);
        }
        return static_cast<double>(ans) / k;
    }
};
```

## LC 680 — Valid Palindrome II (Easy)

[LeetCode](https://leetcode.com/problems/valid-palindrome-ii/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0600-0699/0680.Valid%20Palindrome%20II)

### Problem description

Determine whether s can become a palindrome by deleting at most one character.

### Constraints

- 1 <= s.length <= 10^5
- s consists of lowercase English letters.

### C++20 solution

```cpp
class Solution {
public:
    bool validPalindrome(string s) {
        auto check = [&](int i, int j) {
            for (; i < j; ++i, --j) {
                if (s[i] != s[j]) {
                    return false;
                }
            }
            return true;
        };
        for (int i = 0, j = s.size() - 1; i < j; ++i, --j) {
            if (s[i] != s[j]) {
                return check(i + 1, j) || check(i, j - 1);
            }
        }
        return true;
    }
};
```

## LC 682 — Baseball Game (Easy)

[LeetCode](https://leetcode.com/problems/baseball-game/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0600-0699/0682.Baseball%20Game)

### Problem description

Compute the final sum of a scoring record. An integer adds a new score; '+' adds the sum of the last two scores; 'D' adds twice the last score; 'C' removes the last score. Every operation is valid when it is applied.

### Constraints

- 1 <= operations.length <= 1000
- operations[i] is "C", "D", "+", or a string representing an integer in the range [-3 * 10^4, 3 * 10^4].
- For operation "+", there will always be at least two previous scores on the record.
- For operations "C" and "D", there will always be at least one previous score on the record.

### C++20 solution

```cpp
class Solution {
public:
    int calPoints(vector<string>& operations) {
        vector<int> stk;
        for (auto& op : operations) {
            int n = stk.size();
            if (op == "+") {
                stk.push_back(stk[n - 1] + stk[n - 2]);
            } else if (op == "D") {
                stk.push_back(stk[n - 1] << 1);
            } else if (op == "C") {
                stk.pop_back();
            } else {
                stk.push_back(stoi(op));
            }
        }
        return accumulate(stk.begin(), stk.end(), 0);
    }
};
```

## LC 724 — Find Pivot Index (Easy)

[LeetCode](https://leetcode.com/problems/find-pivot-index/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0700-0799/0724.Find%20Pivot%20Index)

### Problem description

Return the leftmost index whose strictly preceding elements sum to the same value as its strictly following elements. An empty side has sum zero. Return -1 if no index qualifies.

### Constraints

- 1 <= nums.length <= 10^4
- -1000 <= nums[i] <= 1000

### C++20 solution

```cpp
class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int left = 0, right = accumulate(nums.begin(), nums.end(), 0);
        for (int i = 0; i < nums.size(); ++i) {
            right -= nums[i];
            if (left == right) {
                return i;
            }
            left += nums[i];
        }
        return -1;
    }
};
```

## LC 744 — Find Smallest Letter Greater Than Target (Easy)

[LeetCode](https://leetcode.com/problems/find-smallest-letter-greater-than-target/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0700-0799/0744.Find%20Smallest%20Letter%20Greater%20Than%20Target)

### Problem description

In a nondecreasing character array, return the smallest letter strictly greater than target. If none exists, return the first letter.

### Constraints

- 2 <= letters.length <= 10^4
- letters[i] is a lowercase English letter.
- letters is sorted in non-decreasing order.
- letters contains at least two different characters.
- target is a lowercase English letter.

### C++20 solution

```cpp
class Solution {
public:
    char nextGreatestLetter(vector<char>& letters, char target) {
        int i = upper_bound(letters.begin(), letters.end(), target) - letters.begin();
        return letters[i % letters.size()];
    }
};
```

## LC 771 — Jewels and Stones (Easy)

[LeetCode](https://leetcode.com/problems/jewels-and-stones/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0700-0799/0771.Jewels%20and%20Stones)

### Problem description

Each character in jewels is a jewel type. Count the characters in stones belonging to those types. Uppercase and lowercase are distinct.

### Constraints

- 1 <= jewels.length, stones.length <= 50
- jewels and stones consist of only English letters.
- All the characters of jewels are unique.

### C++20 solution

```cpp
class Solution {
public:
    int numJewelsInStones(string jewels, string stones) {
        int s[128] = {0};
        for (char c : jewels) {
            s[c] = 1;
        }
        int ans = 0;
        for (char c : stones) {
            ans += s[c];
        }
        return ans;
    }
};
```

## LC 790 — Domino and Tromino Tiling (Medium)

[LeetCode](https://leetcode.com/problems/domino-and-tromino-tiling/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0700-0799/0790.Domino%20and%20Tromino%20Tiling)

### Problem description

Count tilings of a 2 by n board using dominoes and L-shaped trominoes in any orientation. Every cell must be covered once. Two tilings differ if some adjacent cells share a tile in one tiling only. Return the count modulo 10^9 + 7.

### Constraints

- 1 <= n <= 1000

### C++20 solution

```cpp
class Solution {
public:
    int numTilings(int n) {
        constexpr int mod = 1'000'000'007;
        long long previousFull = 1, full = 1, gap = 0;
        for (int width = 2; width <= n; ++width) {
            long long nextFull = (full + previousFull + 2 * gap) % mod;
            gap = (gap + previousFull) % mod;
            previousFull = full;
            full = nextFull;
        }
        return full;
    }
};
```

## LC 844 — Backspace String Compare (Easy)

[LeetCode](https://leetcode.com/problems/backspace-string-compare/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0800-0899/0844.Backspace%20String%20Compare)

### Problem description

Compare the strings after processing '#' as a backspace, from left to right, in initially empty editors. A backspace in an empty editor has no effect.

### Constraints

- 1 <= s.length, t.length <= 200
- s and t only contain lowercase letters and '#' characters.

### C++20 solution

```cpp
class Solution {
public:
    bool backspaceCompare(string s, string t) {
        int i = s.size() - 1, j = t.size() - 1;
        int skip1 = 0, skip2 = 0;
        for (; i >= 0 || j >= 0; --i, --j) {
            while (i >= 0) {
                if (s[i] == '#') {
                    ++skip1;
                    --i;
                } else if (skip1) {
                    --skip1;
                    --i;
                } else
                    break;
            }
            while (j >= 0) {
                if (t[j] == '#') {
                    ++skip2;
                    --j;
                } else if (skip2) {
                    --skip2;
                    --j;
                } else
                    break;
            }
            if (i >= 0 && j >= 0) {
                if (s[i] != t[j]) return false;
            } else if (i >= 0 || j >= 0)
                return false;
        }
        return true;
    }
};
```

## LC 997 — Find the Town Judge (Easy)

[LeetCode](https://leetcode.com/problems/find-the-town-judge/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/0900-0999/0997.Find%20the%20Town%20Judge)

### Problem description

Find the town judge among labels 1 through n. The judge trusts nobody and every other person trusts the judge. Each trust pair [a, b] means a trusts b. Return -1 unless a unique judge exists.

### Constraints

- 1 <= n <= 1000
- 0 <= trust.length <= 10^4
- trust[i].length == 2
- All the pairs of trust are unique.
- a_i != b_i
- 1 <= a_i, b_i <= n

### C++20 solution

```cpp
class Solution {
public:
    int findJudge(int n, vector<vector<int>>& trust) {
        vector<int> cnt1(n + 1);
        vector<int> cnt2(n + 1);
        for (auto& t : trust) {
            int a = t[0], b = t[1];
            ++cnt1[a];
            ++cnt2[b];
        }
        for (int i = 1; i <= n; ++i) {
            if (cnt1[i] == 0 && cnt2[i] == n - 1) {
                return i;
            }
        }
        return -1;
    }
};
```

## LC 1003 — Check If Word Is Valid After Substitutions (Medium)

[LeetCode](https://leetcode.com/problems/check-if-word-is-valid-after-substitutions/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1003.Check%20If%20Word%20Is%20Valid%20After%20Substitutions)

### Problem description

Determine whether s can be made from the empty string by inserting 'abc' any number of times at any position, including inside the current string.

### Constraints

- 1 <= s.length <= 2 * 10^4
- s consists of letters 'a', 'b', and 'c'

### C++20 solution

```cpp
class Solution {
public:
    bool isValid(string s) {
        if (s.size() % 3) {
            return false;
        }
        string t;
        for (char c : s) {
            t.push_back(c);
            if (t.size() >= 3 && t.substr(t.size() - 3, 3) == "abc") {
                t.erase(t.end() - 3, t.end());
            }
        }
        return t.empty();
    }
};
```

## LC 1005 — Maximize Sum Of Array After K Negations (Easy)

[LeetCode](https://leetcode.com/problems/maximize-sum-of-array-after-k-negations/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1005.Maximize%20Sum%20Of%20Array%20After%20K%20Negations)

### Problem description

Perform exactly k sign flips on array elements. An index may be chosen multiple times. Return the largest achievable array sum.

### Constraints

- 1 <= nums.length <= 10^4
- -100 <= nums[i] <= 100
- 1 <= k <= 10^4

### C++20 solution

```cpp
class Solution {
public:
    int largestSumAfterKNegations(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        for (int& x : nums) {
            ++cnt[x];
        }
        for (int x = -100; x < 0 && k > 0; ++x) {
            if (cnt[x]) {
                int m = min(cnt[x], k);
                cnt[x] -= m;
                cnt[-x] += m;
                k -= m;
            }
        }
        if ((k & 1) && !cnt[0]) {
            for (int x = 1; x <= 100; ++x) {
                if (cnt[x]) {
                    --cnt[x];
                    ++cnt[-x];
                    break;
                }
            }
        }
        int ans = 0;
        for (auto& [x, v] : cnt) {
            ans += x * v;
        }
        return ans;
    }
};
```

## LC 1024 — Video Stitching (Medium)

[LeetCode](https://leetcode.com/problems/video-stitching/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1024.Video%20Stitching)

### Problem description

Each clip [start, end] covers a time interval and can be cut into smaller intervals. Return the minimum number of clips needed to cover [0, time] continuously, or -1 if coverage is impossible.

### Constraints

- 1 <= clips.length <= 100
- 0 <= start_i <= end_i <= 100
- 1 <= time <= 100

### C++20 solution

```cpp
class Solution {
public:
    int videoStitching(vector<vector<int>>& clips, int time) {
        vector<int> last(time);
        for (auto& v : clips) {
            int a = v[0], b = v[1];
            if (a < time) {
                last[a] = max(last[a], b);
            }
        }
        int mx = 0, ans = 0;
        int pre = 0;
        for (int i = 0; i < time; ++i) {
            mx = max(mx, last[i]);
            if (mx <= i) {
                return -1;
            }
            if (pre == i) {
                ++ans;
                pre = mx;
            }
        }
        return ans;
    }
};
```

## LC 1043 — Partition Array for Maximum Sum (Medium)

[LeetCode](https://leetcode.com/problems/partition-array-for-maximum-sum/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1043.Partition%20Array%20for%20Maximum%20Sum)

### Problem description

Partition the array into contiguous blocks of length at most k. Replace every element in each block by that block's maximum. Return the greatest possible resulting sum.

### Constraints

- 1 <= arr.length <= 500
- 0 <= arr[i] <= 10^9
- 1 <= k <= arr.length

### C++20 solution

```cpp
class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> f(n + 1);
        for (int i = 1; i <= n; ++i) {
            int mx = 0;
            for (int j = i; j > max(0, i - k); --j) {
                mx = max(mx, arr[j - 1]);
                f[i] = max(f[i], f[j - 1] + mx * (i - j + 1));
            }
        }
        return f[n];
    }
};
```

## LC 1060 — Missing Element in Sorted Array (Medium)

[LeetCode](https://leetcode.com/problems/missing-element-in-sorted-array/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1060.Missing%20Element%20in%20Sorted%20Array)

### Problem description

Given a sorted array of unique integers, find the kth missing integer counting upward from the first array element. Missing integers may be beyond the final element.

### Constraints

- 1 <= nums.length <= 5 * 10^4
- 1 <= nums[i] <= 10^7
- nums is sorted in ascending order, and all the elements are unique.
- 1 <= k <= 10^8

### C++20 solution

```cpp
class Solution {
public:
    int missingElement(vector<int>& nums, int k) {
        auto missing = [&](int i) {
            return nums[i] - nums[0] - i;
        };
        int n = nums.size();
        if (k > missing(n - 1)) {
            return nums[n - 1] + k - missing(n - 1);
        }
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r) >> 1;
            if (missing(mid) >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return nums[l - 1] + k - missing(l - 1);
    }
};
```

## LC 1087 — Brace Expansion (Medium)

[LeetCode](https://leetcode.com/problems/brace-expansion/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1087.Brace%20Expansion)

### Problem description

Expand a string whose ordinary lowercase letters are fixed. Each non-nested brace group contains comma-separated alternative letters; choose one letter per group. Return every resulting word in lexicographic order.

### Constraints

- 1 <= s.length <= 50
- s consists of curly brackets '{}', commas ',', and lowercase English letters.
- s is guaranteed to be a valid input.
- There are no nested curly brackets.
- All characters inside a pair of consecutive opening and ending curly brackets are different.

### C++20 solution

```cpp
class Solution {
    void expand(const vector<string>& choices, int i, string& word,
                vector<string>& result) {
        if (i == int(choices.size())) {
            result.push_back(word);
            return;
        }
        for (char letter : choices[i]) {
            word.push_back(letter);
            expand(choices, i + 1, word, result);
            word.pop_back();
        }
    }

public:
    vector<string> expand(string s) {
        vector<string> choices;
        int i = 0;
        while (i < int(s.size())) {
            if (s[i] != '{') {
                choices.emplace_back(1, s[i++]);
                continue;
            }
            ++i;
            string letters;
            while (s[i] != '}') {
                if (s[i] != ',') letters.push_back(s[i]);
                ++i;
            }
            ++i;
            sort(letters.begin(), letters.end());
            choices.push_back(move(letters));
        }
        vector<string> result;
        string word;
        expand(choices, 0, word, result);
        return result;
    }
};
```

## LC 1090 — Largest Values From Labels (Medium)

[LeetCode](https://leetcode.com/problems/largest-values-from-labels/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1000-1099/1090.Largest%20Values%20From%20Labels)

### Problem description

Each item has a value and a label. Pick at most numWanted items and at most useLimit items of any one label. Return the greatest obtainable total value.

### Constraints

- n == values.length == labels.length
- 1 <= n <= 2 * 10^4
- 0 <= values[i], labels[i] <= 2 * 10^4
- 1 <= numWanted, useLimit <= n

### C++20 solution

```cpp
class Solution {
public:
    int largestValsFromLabels(vector<int>& values, vector<int>& labels,
                              int numWanted, int useLimit) {
        using Item = pair<int, int>;
        vector<Item> items;
        items.reserve(values.size());
        for (int i = 0; i < int(values.size()); ++i)
            items.emplace_back(values[i], labels[i]);
        priority_queue<Item> candidates(less<Item>{}, move(items));
        unordered_map<int, int> used;
        int total = 0;
        while (numWanted > 0 && !candidates.empty()) {
            auto [value, label] = candidates.top();
            candidates.pop();
            if (used[label] == useLimit) continue;
            ++used[label];
            total += value;
            --numWanted;
        }
        return total;
    }
};
```

## LC 1137 — N-th Tribonacci Number (Easy)

[LeetCode](https://leetcode.com/problems/n-th-tribonacci-number/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1100-1199/1137.N-th%20Tribonacci%20Number)

### Problem description

Return Tribonacci number T(n), where T(0) = 0, T(1) = T(2) = 1, and each subsequent term is the sum of the previous three.

### Constraints

- 0 <= n <= 37
- The answer is guaranteed to fit within a 32-bit integer, ie. answer <= 2^31 - 1.

### C++20 solution

```cpp
class Solution {
public:
    int tribonacci(int n) {
        long long a = 0, b = 1, c = 1;
        while (n--) {
            long long d = a + b + c;
            a = b;
            b = c;
            c = d;
        }
        return (int) a;
    }
};
```

## LC 1161 — Maximum Level Sum of a Binary Tree (Medium)

[LeetCode](https://leetcode.com/problems/maximum-level-sum-of-a-binary-tree/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1100-1199/1161.Maximum%20Level%20Sum%20of%20a%20Binary%20Tree)

### Problem description

Number binary tree levels starting at 1 for the root. Return the smallest level number among the levels with the greatest sum of node values.

### Constraints

- The number of nodes in the tree is in the range [1, 10^4].
- -10^5 <= Node.val <= 10^5

### C++20 solution

```cpp
class Solution {
public:
    int maxLevelSum(TreeNode* root) {
        queue<TreeNode*> q{{root}};
        int mx = INT_MIN;
        int ans = 0;
        int i = 0;
        while (!q.empty()) {
            ++i;
            int s = 0;
            for (int n = q.size(); n; --n) {
                root = q.front();
                q.pop();
                s += root->val;
                if (root->left) {
                    q.push(root->left);
                }
                if (root->right) {
                    q.push(root->right);
                }
            }
            if (mx < s) {
                mx = s;
                ans = i;
            }
        }
        return ans;
    }
};
```

## LC 1282 — Group the People Given the Group Size They Belong To (Medium)

[LeetCode](https://leetcode.com/problems/group-the-people-given-the-group-size-they-belong-to/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1200-1299/1282.Group%20the%20People%20Given%20the%20Group%20Size%20They%20Belong%20To)

### Problem description

For each person i, groupSizes[i] specifies their required group size. Partition all people into groups satisfying these sizes. Every person must appear once. Return any valid grouping; one is guaranteed.

### Constraints

- groupSizes.length == n
- 1 <= n <= 500
- 1 <= groupSizes[i] <= n

### C++20 solution

```cpp
class Solution {
public:
    vector<vector<int>> groupThePeople(vector<int>& groupSizes) {
        int n = groupSizes.size();
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n; ++i) {
            g[groupSizes[i]].push_back(i);
        }
        vector<vector<int>> ans;
        for (int i = 0; i < g.size(); ++i) {
            for (int j = 0; j < g[i].size(); j += i) {
                vector<int> t(g[i].begin() + j, g[i].begin() + j + i);
                ans.push_back(t);
            }
        }
        return ans;
    }
};
```

## LC 1283 — Find the Smallest Divisor Given a Threshold (Medium)

[LeetCode](https://leetcode.com/problems/find-the-smallest-divisor-given-a-threshold/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1200-1299/1283.Find%20the%20Smallest%20Divisor%20Given%20a%20Threshold)

### Problem description

Choose a positive divisor, round each nums[i] divided by it upward, and sum the quotients. Return the smallest divisor for which this sum is at most threshold.

### Constraints

- 1 <= nums.length <= 5 * 10^4
- 1 <= nums[i] <= 10^6
- nums.length <= threshold <= 10^6

### C++20 solution

```cpp
class Solution {
public:
    int smallestDivisor(vector<int>& nums, int threshold) {
        int l = 1;
        int r = *max_element(nums.begin(), nums.end());
        while (l < r) {
            int mid = (l + r) >> 1;
            long long s = 0;
            for (int x : nums) {
                s += (x + mid - 1) / mid;
            }
            if (s <= threshold) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return l;
    }
};
```

## LC 1290 — Convert Binary Number in a Linked List to Integer (Easy)

[LeetCode](https://leetcode.com/problems/convert-binary-number-in-a-linked-list-to-integer/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1200-1299/1290.Convert%20Binary%20Number%20in%20a%20Linked%20List%20to%20Integer)

### Problem description

The nodes of a singly linked list contain binary digits, most significant first. Return the integer they represent.

### Constraints

- The Linked List is not empty.
- Number of nodes will not exceed 30.
- Each node's value is either 0 or 1.

### C++20 solution

```cpp
class Solution {
public:
    int getDecimalValue(ListNode* head) {
        int ans = 0;
        for (; head; head = head->next) {
            ans = ans << 1 | head->val;
        }
        return ans;
    }
};
```

## LC 1302 — Deepest Leaves Sum (Medium)

[LeetCode](https://leetcode.com/problems/deepest-leaves-sum/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1300-1399/1302.Deepest%20Leaves%20Sum)

### Problem description

Return the sum of the deepest leaves of the binary tree.

### Constraints

- The number of nodes in the tree is in the range [1, 10^4].
- 1 <= Node.val <= 100

### C++20 solution

```cpp
class Solution {
public:
    int deepestLeavesSum(TreeNode* root) {
        int ans = 0;
        queue<TreeNode*> q{{root}};
        while (!q.empty()) {
            ans = 0;
            for (int k = q.size(); k; --k) {
                TreeNode* node = q.front();
                q.pop();
                ans += node->val;
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }
        }
        return ans;
    }
};
```

## LC 1334 — Find the City With the Smallest Number of Neighbors at a Threshold Distance (Medium)

[LeetCode](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1300-1399/1334.Find%20the%20City%20With%20the%20Smallest%20Number%20of%20Neighbors%20at%20a%20Threshold%20Distance)

### Problem description

Each edge [u, v, weight] gives an undirected weighted connection. A city can reach another city when their shortest distance is at most distanceThreshold. Return the city that reaches the fewest other cities. Break ties by choosing the largest index.

### Constraints

- 2 <= n <= 100
- 1 <= edges.length <= n * (n - 1) / 2
- edges[i].length == 3
- 0 <= from_i < to_i < n
- 1 <= weight_i, distanceThreshold <= 10^4
- All pairs (from_i, to_i) are distinct.

### C++20 solution

```cpp
class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int threshold) {
        const int inf = 1'000'000'000;
        vector<vector<int>> distance(n, vector<int>(n, inf));
        for (int i = 0; i < n; ++i) distance[i][i] = 0;
        for (const auto& edge : edges) {
            int a = edge[0], b = edge[1], weight = edge[2];
            distance[a][b] = distance[b][a] = weight;
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    distance[i][j] = min(distance[i][j],
                                          distance[i][k] + distance[k][j]);

        int city = 0, fewest = n;
        for (int i = 0; i < n; ++i) {
            int reachable = 0;
            for (int j = 0; j < n; ++j)
                if (i != j && distance[i][j] <= threshold) ++reachable;
            if (reachable <= fewest) {
                fewest = reachable;
                city = i;
            }
        }
        return city;
    }
};
```

## LC 1337 — The K Weakest Rows in a Matrix (Easy)

[LeetCode](https://leetcode.com/problems/the-k-weakest-rows-in-a-matrix/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1300-1399/1337.The%20K%20Weakest%20Rows%20in%20a%20Matrix)

### Problem description

Each row begins with soldiers (1) followed by civilians (0). A row is weaker if it has fewer soldiers, with smaller row index breaking ties. Return the indices of the k weakest rows in order from weakest to strongest.

### Constraints

- m == mat.length
- n == mat[i].length
- 2 <= n, m <= 100
- 1 <= k <= m
- matrix[i][j] is either 0 or 1.

### C++20 solution

```cpp
class Solution {
public:
    vector<int> kWeakestRows(vector<vector<int>>& mat, int k) {
        priority_queue<pair<int, int>> weakest;
        for (int i = 0; i < int(mat.size()); ++i) {
            const auto& row = mat[i];
            int soldiers = partition_point(row.begin(), row.end(),
                [](int value) { return value == 1; }) - row.begin();
            weakest.emplace(soldiers, i);
            if (int(weakest.size()) > k) weakest.pop();
        }
        vector<int> result(k);
        while (!weakest.empty()) {
            result[--k] = weakest.top().second;
            weakest.pop();
        }
        return result;
    }
};
```

## LC 1381 — Design a Stack With Increment Operation (Medium)

[LeetCode](https://leetcode.com/problems/design-a-stack-with-increment-operation/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1300-1399/1381.Design%20a%20Stack%20With%20Increment%20Operation)

### Problem description

Implement CustomStack(maxSize). push(x) adds x unless full. pop() removes and returns the top or returns -1 when empty. increment(k, val) adds val to the bottom min(k, size) elements.

### Constraints

- 1 <= maxSize, x, k <= 1000
- 0 <= val <= 100
- At most 1000 calls will be made to each method of increment, push and pop each separately.

### C++20 solution

```cpp
class CustomStack {
public:
    CustomStack(int maxSize) {
        stk.resize(maxSize);
        add.resize(maxSize);
        i = 0;
    }

    void push(int x) {
        if (i < stk.size()) {
            stk[i++] = x;
        }
    }

    int pop() {
        if (i <= 0) {
            return -1;
        }
        int ans = stk[--i] + add[i];
        if (i > 0) {
            add[i - 1] += add[i];
        }
        add[i] = 0;
        return ans;
    }

    void increment(int k, int val) {
        if (i > 0) {
            add[min(k, i) - 1] += val;
        }
    }

private:
    vector<int> stk;
    vector<int> add;
    int i;
};
```

## LC 1385 — Find the Distance Value Between Two Arrays (Easy)

[LeetCode](https://leetcode.com/problems/find-the-distance-value-between-two-arrays/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1300-1399/1385.Find%20the%20Distance%20Value%20Between%20Two%20Arrays)

### Problem description

Count the values a in arr1 for which there is no value b in arr2 satisfying abs(a - b) <= d.

### Constraints

- 1 <= arr1.length, arr2.length <= 500
- -1000 <= arr1[i], arr2[j] <= 1000
- 0 <= d <= 100

### C++20 solution

```cpp
class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        ranges::sort(arr2);
        int ans = 0;
        for (int x : arr1) {
            auto it = ranges::lower_bound(arr2, x - d);
            if (it == arr2.end() || *it > x + d) {
                ++ans;
            }
        }
        return ans;
    }
};
```

## LC 1405 — Longest Happy String (Medium)

[LeetCode](https://leetcode.com/problems/longest-happy-string/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1400-1499/1405.Longest%20Happy%20String)

### Problem description

Build any longest string using at most a copies of 'a', b copies of 'b', and c copies of 'c', with no three consecutive equal characters. Return the empty string if no character can be used.

### Constraints

- 0 <= a, b, c <= 100
- a + b + c > 0

### C++20 solution

```cpp
class Solution {
public:
    string longestDiverseString(int a, int b, int c) {
        priority_queue<pair<int, char>> available;
        if (a) available.emplace(a, 'a');
        if (b) available.emplace(b, 'b');
        if (c) available.emplace(c, 'c');
        string result;
        while (!available.empty()) {
            auto [count, letter] = available.top();
            available.pop();
            int length = result.size();
            if (length >= 2 && result[length - 1] == letter
                            && result[length - 2] == letter) {
                if (available.empty()) break;
                auto [otherCount, other] = available.top();
                available.pop();
                result.push_back(other);
                if (--otherCount) available.emplace(otherCount, other);
                available.emplace(count, letter);
            } else {
                result.push_back(letter);
                if (--count) available.emplace(count, letter);
            }
        }
        return result;
    }
};
```

## LC 1441 — Build an Array With Stack Operations (Medium)

[LeetCode](https://leetcode.com/problems/build-an-array-with-stack-operations/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1400-1499/1441.Build%20an%20Array%20With%20Stack%20Operations)

### Problem description

Integers 1 through n arrive in order. Build target using 'Push' to put the next integer on the stack and 'Pop' to discard the top. Stop immediately when the stack from bottom to top equals target. Return the sequence of operations.

### Constraints

- 1 <= target.length <= 100
- 1 <= n <= 100
- 1 <= target[i] <= n
- target is strictly increasing.

### C++20 solution

```cpp
class Solution {
public:
    vector<string> buildArray(vector<int>& target, int n) {
        vector<string> ans;
        int cur = 1;
        for (int x : target) {
            while (cur < x) {
                ans.push_back("Push");
                ans.push_back("Pop");
                ++cur;
            }
            ans.push_back("Push");
            ++cur;
        }
        return ans;
    }
};
```

## LC 1462 — Course Schedule IV (Medium)

[LeetCode](https://leetcode.com/problems/course-schedule-iv/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1400-1499/1462.Course%20Schedule%20IV)

### Problem description

A prerequisite pair [a, b] means a must precede b. For each query [u, v], determine whether u is a direct or indirect prerequisite of v. Return the answers in query order.

### Constraints

- 2 <= numCourses <= 100
- 0 <= prerequisites.length <= (numCourses * (numCourses - 1) / 2)
- prerequisites[i].length == 2
- 0 <= a_i, b_i <= numCourses - 1
- a_i != b_i
- All the pairs [a_i, b_i] are unique.
- The prerequisites graph has no cycles.
- 1 <= queries.length <= 10^4
- 0 <= u_i, v_i <= numCourses - 1
- u_i != v_i

### C++20 solution

```cpp
class Solution {
public:
    vector<bool> checkIfPrerequisite(int n, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        vector<vector<bool>> f(n, vector<bool>(n));
        for (auto& p : prerequisites) {
            f[p[0]][p[1]] = true;
        }
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    f[i][j] = f[i][j] || (f[i][k] && f[k][j]);
                }
            }
        }
        vector<bool> ans;
        for (auto& q : queries) {
            ans.push_back(f[q[0]][q[1]]);
        }
        return ans;
    }
};
```

## LC 1475 — Final Prices With a Special Discount in a Shop (Easy)

[LeetCode](https://leetcode.com/problems/final-prices-with-a-special-discount-in-a-shop/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1400-1499/1475.Final%20Prices%20With%20a%20Special%20Discount%20in%20a%20Shop)

### Problem description

For item i, subtract the price of the first later item j with prices[j] <= prices[i]. If no such item exists, its price is unchanged. Return all final prices.

### Constraints

- 1 <= prices.length <= 500
- 1 <= prices[i] <= 1000

### C++20 solution

```cpp
class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {
        stack<int> stk;
        for (int i = prices.size() - 1; ~i; --i) {
            int x = prices[i];
            while (!stk.empty() && stk.top() > x) {
                stk.pop();
            }
            if (!stk.empty()) {
                prices[i] -= stk.top();
            }
            stk.push(x);
        }
        return prices;
    }
};
```

## LC 1539 — Kth Missing Positive Number (Easy)

[LeetCode](https://leetcode.com/problems/kth-missing-positive-number/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1500-1599/1539.Kth%20Missing%20Positive%20Number)

### Problem description

Given a strictly increasing array of positive integers, return the kth positive integer missing from it.

### Constraints

- 1 <= arr.length <= 1000
- 1 <= arr[i] <= 1000
- 1 <= k <= 1000
- arr[i] < arr[j] for 1 <= i < j <= arr.length

### C++20 solution

```cpp
class Solution {
public:
    int findKthPositive(vector<int>& arr, int k) {
        int left = 0, right = arr.size();
        while (left < right) {
            int mid = (left + right) >> 1;
            if (arr[mid] - mid - 1 >= k)
                right = mid;
            else
                left = mid + 1;
        }
        return left + k;
    }
};
```

## LC 1598 — Crawler Log Folder (Easy)

[LeetCode](https://leetcode.com/problems/crawler-log-folder/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1500-1599/1598.Crawler%20Log%20Folder)

### Problem description

Start in the main folder. Log entries '../', './', and 'name/' respectively go to the parent, stay put, or enter a child. The parent operation at the main folder leaves you there. Return how many parent moves are required to return to the main folder at the end.

### Constraints

- 1 <= logs.length <= 10^3
- 2 <= logs[i].length <= 10
- logs[i] contains lowercase English letters, digits, '.', and '/'.
- logs[i] follows the format described in the statement.
- Folder names consist of lowercase English letters and digits.

### C++20 solution

```cpp
class Solution {
public:
    int minOperations(vector<string>& logs) {
        int ans = 0;
        for (auto& v : logs) {
            if (v == "../") {
                ans = max(0, ans - 1);
            } else if (v[0] != '.') {
                ++ans;
            }
        }
        return ans;
    }
};
```

## LC 1608 — Special Array With X Elements Greater Than or Equal X (Easy)

[LeetCode](https://leetcode.com/problems/special-array-with-x-elements-greater-than-or-equal-x/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1600-1699/1608.Special%20Array%20With%20X%20Elements%20Greater%20Than%20or%20Equal%20X)

### Problem description

Return x if exactly x elements of nums are at least x. The value x need not occur in nums and is unique if it exists. Return -1 otherwise.

### Constraints

- 1 <= nums.length <= 100
- 0 <= nums[i] <= 1000

### C++20 solution

```cpp
class Solution {
public:
    int specialArray(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int left = 1, right = n + 1;
        while (left < right) {
            int x = midpoint(left, right);
            int atLeast = nums.end() - lower_bound(nums.begin(), nums.end(), x);
            if (atLeast > x) left = x + 1;
            else right = x;
        }
        int atLeast = nums.end() - lower_bound(nums.begin(), nums.end(), left);
        return atLeast == left ? left : -1;
    }
};
```

## LC 1673 — Find the Most Competitive Subsequence (Medium)

[LeetCode](https://leetcode.com/problems/find-the-most-competitive-subsequence/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1600-1699/1673.Find%20the%20Most%20Competitive%20Subsequence)

### Problem description

Return the lexicographically smallest subsequence of nums of length k. A subsequence preserves the elements' relative order.

### Constraints

- 1 <= nums.length <= 10^5
- 0 <= nums[i] <= 10^9
- 1 <= k <= nums.length

### C++20 solution

```cpp
class Solution {
public:
    vector<int> mostCompetitive(vector<int>& nums, int k) {
        vector<int> stk;
        int n = nums.size();
        for (int i = 0; i < n; ++i) {
            while (stk.size() && stk.back() > nums[i] && stk.size() + n - i > k) {
                stk.pop_back();
            }
            if (stk.size() < k) {
                stk.push_back(nums[i]);
            }
        }
        return stk;
    }
};
```

## LC 1705 — Maximum Number of Eaten Apples (Medium)

[LeetCode](https://leetcode.com/problems/maximum-number-of-eaten-apples/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1700-1799/1705.Maximum%20Number%20of%20Eaten%20Apples)

### Problem description

On day i, apples[i] apples grow and become inedible on day i + days[i]. You may eat at most one fresh apple per day, including after the input ends. Return the maximum number you can eat.

### Constraints

- n == apples.length == days.length
- 1 <= n <= 2 * 10^4
- 0 <= apples[i], days[i] <= 2 * 10^4
- days[i] = 0 if and only if apples[i] = 0.

### C++20 solution

```cpp
class Solution {
public:
    int eatenApples(vector<int>& apples, vector<int>& days) {
        using pii = pair<int, int>;
        priority_queue<pii, vector<pii>, greater<pii>> q;
        int n = days.size();
        int ans = 0, i = 0;
        while (i < n || !q.empty()) {
            if (i < n && apples[i]) {
                q.emplace(i + days[i] - 1, apples[i]);
            }
            while (!q.empty() && q.top().first < i) {
                q.pop();
            }
            if (!q.empty()) {
                auto [t, v] = q.top();
                q.pop();
                --v;
                ++ans;
                if (v && t > i) {
                    q.emplace(t, v);
                }
            }
            ++i;
        }
        return ans;
    }
};
```

## LC 1717 — Maximum Score From Removing Substrings (Medium)

[LeetCode](https://leetcode.com/problems/maximum-score-from-removing-substrings/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1700-1799/1717.Maximum%20Score%20From%20Removing%20Substrings)

### Problem description

Deleting an adjacent 'ab' earns x points; deleting an adjacent 'ba' earns y points. After each deletion the remaining characters join together. Return the greatest score obtainable by any sequence of deletions.

### Constraints

- 1 <= s.length <= 10^5
- 1 <= x, y <= 10^4
- s consists of lowercase English letters.

### C++20 solution

```cpp
class Solution {
public:
    int maximumGain(string s, int x, int y) {
        char a = 'a', b = 'b';
        if (x < y) {
            swap(x, y);
            swap(a, b);
        }

        int ans = 0, cnt1 = 0, cnt2 = 0;
        for (char c : s) {
            if (c == a) {
                cnt1++;
            } else if (c == b) {
                if (cnt1) {
                    ans += x;
                    cnt1--;
                } else {
                    cnt2++;
                }
            } else {
                ans += min(cnt1, cnt2) * y;
                cnt1 = 0;
                cnt2 = 0;
            }
        }
        ans += min(cnt1, cnt2) * y;
        return ans;
    }
};
```

## LC 1774 — Closest Dessert Cost (Medium)

[LeetCode](https://leetcode.com/problems/closest-dessert-cost/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1700-1799/1774.Closest%20Dessert%20Cost)

### Problem description

Choose exactly one base and zero, one, or two units of each topping. Return the total dessert cost closest to target. If two costs are equally close, choose the lower cost.

### Constraints

- n == baseCosts.length
- m == toppingCosts.length
- 1 <= n, m <= 10
- 1 <= baseCosts[i], toppingCosts[i] <= 10^4
- 1 <= target <= 10^4

### C++20 solution

```cpp
class Solution {
    void search(const vector<int>& toppings, int index,
                int cost, int target, int& best) {
        int difference = abs(cost - target);
        int bestDifference = abs(best - target);
        if (difference < bestDifference ||
            (difference == bestDifference && cost < best)) best = cost;
        if (index == int(toppings.size()) || cost >= target) return;
        for (int units = 0; units <= 2; ++units)
            search(toppings, index + 1, cost + units * toppings[index],
                   target, best);
    }

public:
    int closestCost(vector<int>& bases, vector<int>& toppings, int target) {
        int best = bases.front();
        for (int base : bases) search(toppings, 0, base, target, best);
        return best;
    }
};
```

## LC 1786 — Number of Restricted Paths From First to Last Node (Medium)

[LeetCode](https://leetcode.com/problems/number-of-restricted-paths-from-first-to-last-node/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1700-1799/1786.Number%20of%20Restricted%20Paths%20From%20First%20to%20Last%20Node)

### Problem description

The undirected weighted graph has vertices 1 through n. A restricted path to n must strictly decrease the shortest distance to n at each step. Count restricted paths from 1 to n modulo 10^9 + 7.

### Constraints

- 1 <= n <= 2 * 10^4
- n - 1 <= edges.length <= 4 * 10^4
- edges[i].length == 3
- 1 <= u_i, v_i <= n
- u_i != v_i
- 1 <= weight_i <= 10^5
- There is at most one edge between any two nodes.
- There is at least one path between any two nodes.

### C++20 solution

```cpp
class Solution {
public:
    int countRestrictedPaths(int n, vector<vector<int>>& edges) {
        using Edge = pair<int, int>;
        using Step = pair<long long, int>;
        constexpr int mod = 1'000'000'007;
        vector<vector<Edge>> graph(n + 1);
        for (const auto& edge : edges) {
            int a = edge[0], b = edge[1], weight = edge[2];
            graph[a].emplace_back(b, weight);
            graph[b].emplace_back(a, weight);
        }
        vector<long long> distance(n + 1, LLONG_MAX);
        vector<int> ways(n + 1);
        vector<int> order;
        priority_queue<Step, vector<Step>, greater<Step>> pending;
        distance[n] = 0;
        pending.emplace(0, n);
        while (!pending.empty()) {
            auto [cost, node] = pending.top();
            pending.pop();
            if (cost != distance[node]) continue;
            order.push_back(node);
            for (auto [neighbor, weight] : graph[node]) {
                if (cost + weight < distance[neighbor]) {
                    distance[neighbor] = cost + weight;
                    pending.emplace(cost + weight, neighbor);
                }
            }
        }
        ways[n] = 1;
        for (int node : order)
            for (auto [neighbor, weight] : graph[node])
                if (distance[neighbor] > distance[node])
                    ways[neighbor] = (ways[neighbor] + ways[node]) % mod;
        return ways[1];
    }
};
```

## LC 1801 — Number of Orders in the Backlog (Medium)

[LeetCode](https://leetcode.com/problems/number-of-orders-in-the-backlog/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1800-1899/1801.Number%20of%20Orders%20in%20the%20Backlog)

### Problem description

Process batches [price, amount, type] in order. A buy (type 0) matches the cheapest pending sell at or below its price. A sell (type 1) matches the most expensive pending buy at or above its price. Keep matching until the batch is exhausted or no match exists, and store any remainder. Return the number of pending orders modulo 10^9 + 7.

### Constraints

- 1 <= orders.length <= 10^5
- orders[i].length == 3
- 1 <= price_i, amount_i <= 10^9
- orderType_i is either 0 or 1.

### C++20 solution

```cpp
class Solution {
public:
    int getNumberOfBacklogOrders(vector<vector<int>>& orders) {
        using pii = pair<int, int>;
        priority_queue<pii, vector<pii>, greater<pii>> sell;
        priority_queue<pii> buy;
        for (auto& e : orders) {
            int p = e[0], a = e[1], t = e[2];
            if (t == 0) {
                while (a && !sell.empty() && sell.top().first <= p) {
                    auto [x, y] = sell.top();
                    sell.pop();
                    if (a >= y) {
                        a -= y;
                    } else {
                        sell.push({x, y - a});
                        a = 0;
                    }
                }
                if (a) {
                    buy.push({p, a});
                }
            } else {
                while (a && !buy.empty() && buy.top().first >= p) {
                    auto [x, y] = buy.top();
                    buy.pop();
                    if (a >= y) {
                        a -= y;
                    } else {
                        buy.push({x, y - a});
                        a = 0;
                    }
                }
                if (a) {
                    sell.push({p, a});
                }
            }
        }
        long long ans = 0;
        while (!buy.empty()) {
            ans += buy.top().second;
            buy.pop();
        }
        while (!sell.empty()) {
            ans += sell.top().second;
            sell.pop();
        }
        const int mod = 1e9 + 7;
        return ans % mod;
    }
};
```

## LC 1836 — Remove Duplicates From an Unsorted Linked List (Medium)

[LeetCode](https://leetcode.com/problems/remove-duplicates-from-an-unsorted-linked-list/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1800-1899/1836.Remove%20Duplicates%20From%20an%20Unsorted%20Linked%20List)

### Problem description

Remove every node whose value occurs more than once anywhere in an unsorted singly linked list. Return the remaining list in its original relative order.

### Constraints

- The number of nodes in the list is in the range [1, 10^5]
- 1 <= Node.val <= 10^5

### C++20 solution

```cpp
class Solution {
public:
    ListNode* deleteDuplicatesUnsorted(ListNode* head) {
        unordered_map<int, int> cnt;
        for (ListNode* cur = head; cur; cur = cur->next) {
            cnt[cur->val]++;
        }
        ListNode dummy(0, head);
        for (ListNode *pre = &dummy, *cur = head; cur; cur = cur->next) {
            if (cnt[cur->val] > 1) {
                pre->next = cur->next;
            } else {
                pre = cur;
            }
        }
        return dummy.next;
    }
};
```

## LC 1845 — Seat Reservation Manager (Medium)

[LeetCode](https://leetcode.com/problems/seat-reservation-manager/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1800-1899/1845.Seat%20Reservation%20Manager)

### Problem description

Implement SeatManager(n) for seats numbered 1 through n, initially available. reserve() reserves and returns the smallest available number. unreserve(seatNumber) makes that reserved seat available again. Calls are valid.

### Constraints

- 1 <= n <= 10^5
- 1 <= seatNumber <= n
- For each call to reserve, it is guaranteed that there will be at least one unreserved seat.
- For each call to unreserve, it is guaranteed that seatNumber will be reserved.
- At most 10^5 calls in total will be made to reserve and unreserve.

### C++20 solution

```cpp
class SeatManager {
    int nextSeat = 1;
    priority_queue<int, vector<int>, greater<int>> returned;

public:
    SeatManager(int) {}

    int reserve() {
        if (returned.empty()) return nextSeat++;
        int seat = returned.top();
        returned.pop();
        return seat;
    }

    void unreserve(int seatNumber) {
        returned.push(seatNumber);
    }
};
```

## LC 1976 — Number of Ways to Arrive at Destination (Medium)

[LeetCode](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/1900-1999/1976.Number%20of%20Ways%20to%20Arrive%20at%20Destination)

### Problem description

The undirected connected road network has vertices 0 through n - 1. Each road [u, v, time] connects its endpoints with a positive travel time. Count the routes that achieve the shortest travel time from 0 to n - 1, modulo 10^9 + 7.

### Constraints

- 1 <= n <= 200
- n - 1 <= roads.length <= n * (n - 1) / 2
- roads[i].length == 3
- 0 <= u_i, v_i <= n - 1
- 1 <= time_i <= 10^9
- u_i != v_i
- There is at most one road connecting any two intersections.
- You can reach any intersection from any other intersection.

### C++20 solution

```cpp
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        using Step = pair<long long, int>;
        constexpr int mod = 1'000'000'007;
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& road : roads) {
            int a = road[0], b = road[1], time = road[2];
            graph[a].emplace_back(b, time);
            graph[b].emplace_back(a, time);
        }
        vector<long long> distance(n, LLONG_MAX);
        vector<int> ways(n);
        priority_queue<Step, vector<Step>, greater<Step>> pending;
        distance[0] = 0;
        ways[0] = 1;
        pending.emplace(0, 0);
        while (!pending.empty()) {
            auto [time, node] = pending.top();
            pending.pop();
            if (time != distance[node]) continue;
            for (auto [neighbor, weight] : graph[node]) {
                long long candidate = time + weight;
                if (candidate < distance[neighbor]) {
                    distance[neighbor] = candidate;
                    ways[neighbor] = ways[node];
                    pending.emplace(candidate, neighbor);
                } else if (candidate == distance[neighbor]) {
                    ways[neighbor] = (ways[neighbor] + ways[node]) % mod;
                }
            }
        }
        return ways.back();
    }
};
```

## LC 2002 — Maximum Product of the Length of Two Palindromic Subsequences (Medium)

[LeetCode](https://leetcode.com/problems/maximum-product-of-the-length-of-two-palindromic-subsequences/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2000-2099/2002.Maximum%20Product%20of%20the%20Length%20of%20Two%20Palindromic%20Subsequences)

### Problem description

Choose two disjoint subsequences of s that are both palindromes. No original index can belong to both subsequences. Return the maximum product of their lengths.

### Constraints

- 2 <= s.length <= 12
- s consists of lowercase English letters only.

### C++20 solution

```cpp
class Solution {
    bool palindrome(const string& word) {
        return equal(word.begin(), word.begin() + word.size() / 2,
                     word.rbegin());
    }

    void search(const string& s, int i, string& first,
                string& second, int& best) {
        if (i == int(s.size())) {
            int product = first.size() * second.size();
            if (product > best && palindrome(first) && palindrome(second))
                best = product;
            return;
        }
        search(s, i + 1, first, second, best);
        first.push_back(s[i]);
        search(s, i + 1, first, second, best);
        first.pop_back();
        second.push_back(s[i]);
        search(s, i + 1, first, second, best);
        second.pop_back();
    }

public:
    int maxProduct(string s) {
        int best = 0;
        string first, second;
        search(s, 0, first, second, best);
        return best;
    }
};
```

## LC 2046 — Sort Linked List Already Sorted Using Absolute Values (Medium)

[LeetCode](https://leetcode.com/problems/sort-linked-list-already-sorted-using-absolute-values/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2000-2099/2046.Sort%20Linked%20List%20Already%20Sorted%20Using%20Absolute%20Values)

### Problem description

The nodes of the linked list are sorted by absolute value. Relink the nodes so they are sorted by signed value in nondecreasing order. Return the new head.

### Constraints

- The number of nodes in the list is the range [1, 10^5].
- -5000 <= Node.val <= 5000
- head is sorted in non-decreasing order using the absolute value of its nodes.
- Can you think of a solution with O(n) time complexity?

### C++20 solution

```cpp
class Solution {
public:
    ListNode* sortLinkedList(ListNode* head) {
        ListNode* prev = head;
        ListNode* curr = head->next;
        while (curr) {
            if (curr->val < 0) {
                auto t = curr->next;
                prev->next = t;
                curr->next = head;
                head = curr;
                curr = t;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
        return head;
    }
};
```

## LC 2054 — Two Best Non-Overlapping Events (Medium)

[LeetCode](https://leetcode.com/problems/two-best-non-overlapping-events/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2000-2099/2054.Two%20Best%20Non-Overlapping%20Events)

### Problem description

An event [start, end, value] includes both endpoint times. Attend at most two events with no overlapping times; a second event must start strictly after the first ends. Return the greatest total value.

### Constraints

- 2 <= events.length <= 10^5
- events[i].length == 3
- 1 <= startTime_i <= endTime_i <= 10^9
- 1 <= value_i <= 10^6

### C++20 solution

```cpp
class Solution {
public:
    int maxTwoEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());
        using EndAndValue = pair<int, int>;
        priority_queue<EndAndValue, vector<EndAndValue>,
                       greater<EndAndValue>> pending;
        int bestFinished = 0, answer = 0;
        for (const auto& event : events) {
            int start = event[0], end = event[1], value = event[2];
            while (!pending.empty() && pending.top().first < start) {
                bestFinished = max(bestFinished, pending.top().second);
                pending.pop();
            }
            answer = max(answer, bestFinished + value);
            pending.emplace(end, value);
        }
        return answer;
    }
};
```

## LC 2140 — Solving Questions With Brainpower (Medium)

[LeetCode](https://leetcode.com/problems/solving-questions-with-brainpower/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2100-2199/2140.Solving%20Questions%20With%20Brainpower)

### Problem description

Process questions in their given order. Solving question i earns points[i] and forces you to skip the next brainpower[i] questions; skipping it earns nothing. Return the greatest obtainable score.

### Constraints

- 1 <= questions.length <= 10^5
- questions[i].length == 2
- 1 <= points_i, brainpower_i <= 10^5

### C++20 solution

```cpp
class Solution {
public:
    long long mostPoints(vector<vector<int>>& questions) {
        int n = questions.size();
        vector<long long> best(n + 1);
        for (int i = n - 1; i >= 0; --i) {
            int next = min(n, i + questions[i][1] + 1);
            best[i] = max(best[i + 1], questions[i][0] + best[next]);
        }
        return best[0];
    }
};
```

## LC 2212 — Maximum Points in an Archery Competition (Medium)

[LeetCode](https://leetcode.com/problems/maximum-points-in-an-archery-competition/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2200-2299/2212.Maximum%20Points%20in%20an%20Archery%20Competition)

### Problem description

Alice has already shot aliceArrows[i] arrows at scoring section i, for i from 0 to 11. Bob must distribute exactly numArrows; he earns i only by shooting strictly more arrows than Alice at section i. Return any allocation maximizing Bob's own score.

### Constraints

- 1 <= numArrows <= 10^5
- aliceArrows.length == bobArrows.length == 12
- 0 <= aliceArrows[i], bobArrows[i] <= numArrows
- sum(aliceArrows[i]) == numArrows

### C++20 solution

```cpp
class Solution {
    void search(const vector<int>& alice, int section, int arrows,
                int score, vector<int>& allocation, int& best,
                vector<int>& answer) {
        if (section == 0) {
            if (score <= best) return;
            best = score;
            answer = allocation;
            answer[0] = arrows;
            return;
        }
        search(alice, section - 1, arrows, score, allocation, best, answer);
        int needed = alice[section] + 1;
        if (needed <= arrows) {
            allocation[section] = needed;
            search(alice, section - 1, arrows - needed, score + section,
                   allocation, best, answer);
            allocation[section] = 0;
        }
    }

public:
    vector<int> maximumBobPoints(int arrows, vector<int>& alice) {
        vector<int> allocation(12), answer(12);
        int best = -1;
        search(alice, 11, arrows, 0, allocation, best, answer);
        return answer;
    }
};
```

## LC 2389 — Longest Subsequence With Limited Sum (Easy)

[LeetCode](https://leetcode.com/problems/longest-subsequence-with-limited-sum/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2300-2399/2389.Longest%20Subsequence%20With%20Limited%20Sum)

### Problem description

For each query budget, return the longest length of a subsequence of nums whose sum does not exceed that budget. Return the lengths in query order.

### Constraints

- n == nums.length
- m == queries.length
- 1 <= n, m <= 1000
- 1 <= nums[i], queries[i] <= 10^6

### C++20 solution

```cpp
class Solution {
public:
    vector<int> answerQueries(vector<int>& nums, vector<int>& queries) {
        ranges::sort(nums);
        for (int i = 1; i < nums.size(); i++) {
            nums[i] += nums[i - 1];
        }
        vector<int> ans;
        for (const auto& q : queries) {
            ans.emplace_back(upper_bound(nums.begin(), nums.end(), q) - nums.begin());
        }
        return ans;
    }
};
```

## LC 2406 — Divide Intervals Into Minimum Number of Groups (Medium)

[LeetCode](https://leetcode.com/problems/divide-intervals-into-minimum-number-of-groups/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2400-2499/2406.Divide%20Intervals%20Into%20Minimum%20Number%20of%20Groups)

### Problem description

Partition closed intervals into groups where intervals in a group never intersect, even at endpoints. Return the minimum possible number of groups.

### Constraints

- 1 <= intervals.length <= 10^5
- intervals[i].length == 2
- 1 <= left_i <= right_i <= 10^6

### C++20 solution

```cpp
class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        priority_queue<int, vector<int>, greater<int>> q;
        for (auto& e : intervals) {
            if (q.size() && q.top() < e[0]) {
                q.pop();
            }
            q.push(e[1]);
        }
        return q.size();
    }
};
```

## LC 2529 — Maximum Count of Positive Integer and Negative Integer (Easy)

[LeetCode](https://leetcode.com/problems/maximum-count-of-positive-integer-and-negative-integer/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2500-2599/2529.Maximum%20Count%20of%20Positive%20Integer%20and%20Negative%20Integer)

### Problem description

For a nondecreasing integer array, return the greater of the number of positive elements and the number of negative elements. Zero counts toward neither group.

### Constraints

- 1 <= nums.length <= 2000
- -2000 <= nums[i] <= 2000
- nums is sorted in a non-decreasing order.

### C++20 solution

```cpp
class Solution {
public:
    int maximumCount(vector<int>& nums) {
        int a = nums.end() - lower_bound(nums.begin(), nums.end(), 1);
        int b = lower_bound(nums.begin(), nums.end(), 0) - nums.begin();
        return max(a, b);
    }
};
```

## LC 2530 — Maximal Score After Applying K Operations (Medium)

[LeetCode](https://leetcode.com/problems/maximal-score-after-applying-k-operations/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/2500-2599/2530.Maximal%20Score%20After%20Applying%20K%20Operations)

### Problem description

Repeat k times: select an element x, add x to the score, and replace it with ceil(x / 3). Return the highest attainable score.

### Constraints

- 1 <= nums.length, k <= 10^5
- 1 <= nums[i] <= 10^9

### C++20 solution

```cpp
class Solution {
public:
    long long maxKelements(vector<int>& nums, int k) {
        priority_queue<int> pq(nums.begin(), nums.end());
        long long ans = 0;
        while (k--) {
            int v = pq.top();
            pq.pop();
            ans += v;
            pq.push((v + 2) / 3);
        }
        return ans;
    }
};
```

## LC 3264 — Final Array State After K Multiplication Operations I (Easy)

[LeetCode](https://leetcode.com/problems/final-array-state-after-k-multiplication-operations-i/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/3200-3299/3264.Final%20Array%20State%20After%20K%20Multiplication%20Operations%20I)

### Problem description

Repeat k times: multiply the smallest element by multiplier, breaking ties with the smallest index. Return the array after all operations.

### Constraints

- 1 <= nums.length <= 100
- 1 <= nums[i] <= 100
- 1 <= k <= 10
- 1 <= multiplier <= 5

### C++20 solution

```cpp
class Solution {
public:
    vector<int> getFinalState(vector<int>& nums, int k, int multiplier) {
        using Entry = pair<int, int>;
        vector<Entry> entries;
        entries.reserve(nums.size());
        for (int i = 0; i < int(nums.size()); ++i)
            entries.emplace_back(nums[i], i);
        priority_queue<Entry, vector<Entry>, greater<Entry>> smallest(
            greater<Entry>{}, move(entries));
        while (k-- > 0) {
            auto [value, index] = smallest.top();
            smallest.pop();
            nums[index] = value * multiplier;
            smallest.emplace(nums[index], index);
        }
        return nums;
    }
};
```

## LC 3275 — K-th Nearest Obstacle Queries (Medium)

[LeetCode](https://leetcode.com/problems/k-th-nearest-obstacle-queries/) · [Doocs reference](https://github.com/doocs/leetcode/tree/d234cf451a6bdf182ef9fccad9071faa7eb9af6b/solution/3200-3299/3275.K-th%20Nearest%20Obstacle%20Queries)

### Problem description

Each query adds an obstacle at a distinct coordinate. After each insertion, return the kth smallest Manhattan distance to the origin among obstacles so far, or -1 if fewer than k exist. Distance from (x, y) is abs(x) + abs(y).

### Constraints

- 1 <= queries.length <= 2 * 10^5
- All queries[i] are unique.
- -10^9 <= queries[i][0], queries[i][1] <= 10^9
- 1 <= k <= 10^5

### C++20 solution

```cpp
class Solution {
public:
    vector<int> resultsArray(vector<vector<int>>& queries, int k) {
        vector<int> ans;
        priority_queue<int> pq;
        for (const auto& q : queries) {
            int x = abs(q[0]) + abs(q[1]);
            pq.push(x);
            if (pq.size() > k) {
                pq.pop();
            }
            ans.push_back(pq.size() == k ? pq.top() : -1);
        }
        return ans;
    }
};
```
