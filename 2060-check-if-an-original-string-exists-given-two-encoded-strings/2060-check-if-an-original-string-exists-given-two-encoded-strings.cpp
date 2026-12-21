class Solution {
public:
    unordered_set<int> seen;

    bool solve(string &s1, string &s2, int i, int j, int diff) {
        if (i == s1.size() && j == s2.size())
            return diff == 0;

        int key = ((i * 41 + j) * 20001) + diff + 10000;

        if (seen.count(key))
            return false;

        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < s1.size() && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + s1[k] - '0';

                if (solve(s1, s2, k + 1, j, diff + num))
                    return true;
            }
        }

        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < s2.size() && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + s2[k] - '0';

                if (solve(s1, s2, i, k + 1, diff - num))
                    return true;
            }
        }

        if (diff > 0 && j < s2.size() && islower(s2[j])) {
            if (solve(s1, s2, i, j + 1, diff - 1))
                return true;
        }

        if (diff < 0 && i < s1.size() && islower(s1[i])) {
            if (solve(s1, s2, i + 1, j, diff + 1))
                return true;
        }

        if (diff == 0 && i < s1.size() && j < s2.size() &&
            s1[i] == s2[j] && islower(s1[i])) {
            if (solve(s1, s2, i + 1, j + 1, 0))
                return true;
        }

        seen.insert(key);
        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        seen.clear();
        seen.reserve(10000);

        return solve(s1, s2, 0, 0, 0);
    }
};