class Solution {
public:
    string alienOrder(vector<string>& words) {
        vector<vector<int>> graph(26);
        vector<int> indegree(26);
        vector<bool> seen(26);
        queue<int> q;
        string ans;
        for (auto& w : words)
            for (char c : w)
                seen[c - 'a'] = true;

        for (int i = 0; i < words.size() - 1; i++) {
            int len = min(words[i].size(), words[i + 1].size());
            bool found = false;
            for (int j = 0; j < len; j++) {
                if (words[i][j] != words[i + 1][j]) {
                    int a = words[i][j] - 'a';
                    int b = words[i + 1][j] - 'a';
                    graph[a].push_back(b);
                    indegree[b]++;
                    found = true;
                    break;
                }
            }
            if (!found && words[i].size() > words[i + 1].size())
                return "";
        }

        for (int i = 0; i < 26; i++) {
            if (seen[i] && indegree[i] == 0) {
                q.push(i);
            }
        }
        
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            
            ans += char(cur + 'a');
            for (int next : graph[cur]) {
                indegree[next]--;
                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        int total = count(seen.begin(), seen.end(), true);
        return ans.size() == total ? ans : "";
    }
};