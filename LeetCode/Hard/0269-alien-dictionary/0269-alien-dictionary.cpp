class Solution {
public:
    string alienOrder(vector<string>& words) {
    vector<vector<int>> graph(26);
    vector<int> indegree(26, -1);              // -1 = 没出现过
    for (auto& w : words)
        for (char c : w) indegree[c - 'a'] = 0;

    // 1. 比相邻单词，推关系
    for (int i = 0; i + 1 < words.size(); i++) {
        string &a = words[i], &b = words[i + 1];
        int j = 0;
        while (j < a.size() && j < b.size() && a[j] == b[j]) j++;
        if (j == b.size() && j < a.size()) return "";   // abc 在 ab 上面
        if (j == a.size()) continue;                    // ab 在 abc 上面，正常
        graph[a[j] - 'a'].push_back(b[j] - 'a');
        indegree[b[j] - 'a']++;
    }

    // 2. 课程表
    queue<int> q;
    for (int i = 0; i < 26; i++)
        if (indegree[i] == 0) q.push(i);
    string ans;
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        ans += char(cur + 'a');
        for (int next : graph[cur])
            if (--indegree[next] == 0) q.push(next);
    }

    // 3. 还有人在等，就是有圈
    for (int d : indegree)
        if (d > 0) return "";
    return ans;
    }
};