#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <map>

using namespace std;

const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int bfs_region(const vector<string>& region, const vector<pair<int, int>>& start) {
    map<vector<pair<int, int>>, int> steps;
    queue<vector<pair<int, int>>> q;
    steps[start] = 0;
    q.push(start);
    while(!q.empty()) {
        const auto state = q.front();
        q.pop();
        int s = steps.at(state);
        for(int i = 0; i < 4; ++i) {
            auto next = state;
            for(int j = 0; j < state.size(); ++j) {
                int nx = next[j].first + dx[i];
                int ny = next[j].second + dy[i];
                bool in_bounds = 0 <= nx && nx < region.size() &&
                    0 <= ny && ny < region[nx].size();
                if(in_bounds && region[nx][ny] != '#') {
                    next[j] = make_pair(nx, ny);
                }
            }
            if(!steps.count(next)) {
                steps[next] = s + 1;
                q.push(next);
                bool done = true;
                for(const auto& [nx, ny] : next) {
                    done = done && region[nx][ny] == 'S';
                }
                if(done) {
                    return s + 1;
                }
            }
        }
    }
    return -1;
}

int main() {
    vector<string> input;
    string line;
    while(getline(cin, line)) {input.emplace_back(line);
    }

    vector<vector<string>> regions;
    for(int i = 0; i < input.size();) {
        regions.emplace_back(0);
        while(i < input.size() && !input[i].empty()) {
            regions.back().emplace_back(input[i]);
            i++;
        }
        i++;
    }

    long long ans = 1;
    for(const auto& region : regions) {
        vector<pair<int, int>> robots;
        for(int i = 0; i < region.size(); ++i) {
            for(int j = 0; j < region[i].size(); ++j) {
                if(region[i][j] == '@') {
                    robots.emplace_back(i, j);
                }
            }
        }
        if(robots.size() > 5) {
            cout << "skipped\n";
            continue;
        }
        int steps = bfs_region(region, robots);
        cout << steps << endl;
        ans *= steps;
    }
    cout << ans << endl;
}
