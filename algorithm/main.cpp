#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

// Đồ thị Bipartite: User -> Tập hợp các Repositories user đã thả Star
typedef map<string, set<string>> BipartiteGraph;

void buildGraph(const string& filename, BipartiteGraph& graph) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Khong the mo file: " << filename << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string user, repo;
        
        if (getline(ss, user, ',') && getline(ss, repo, ',')) {
            user.erase(0, user.find_first_not_of(" \t\r\n"));
            user.erase(user.find_last_not_of(" \t\r\n") + 1);
            repo.erase(0, repo.find_first_not_of(" \t\r\n"));
            repo.erase(repo.find_last_not_of(" \t\r\n") + 1);
            
            graph[user].insert(repo);
        }
    }
    file.close();
}

int getCommonNeighbors(const set<string>& u1_repos, const set<string>& u2_repos) {
    vector<string> intersection;
    set_intersection(u1_repos.begin(), u1_repos.end(),
                     u2_repos.begin(), u2_repos.end(),
                     back_inserter(intersection));
    return intersection.size();
}

double getJaccardCoefficient(const set<string>& u1_repos, const set<string>& u2_repos) {
    if (u1_repos.empty() && u2_repos.empty()) return 0.0;
    
    int common = getCommonNeighbors(u1_repos, u2_repos);
    int total_unique = u1_repos.size() + u2_repos.size() - common;
    
    if (total_unique == 0) return 0.0;
    return static_cast<double>(common) / total_unique;
}

int main() {
    BipartiteGraph graph;
    string data_file = "../data/edge_list.txt";
    string input_file = "../data/input_url.txt";
    
    cout << "[INFO] Loading Graph Data (User-Repo) from file..." << endl;
    buildGraph(data_file, graph);
    
    if (graph.empty()) {
        cerr << "[ERROR] Graph is empty! Check data file or API limits." << endl;
        return 1;
    }

    // Đọc Target User từ file input
    string target_user = "";
    ifstream infile(input_file);
    if (infile.is_open()) {
        string url;
        if (getline(infile, url)) {
            size_t pos = url.find_last_of('/');
            if (pos != string::npos) {
                target_user = url.substr(pos + 1);
            }
        }
        infile.close();
    }

    if (target_user.empty() || graph.find(target_user) == graph.end()) {
        cout << "[WARN] Target user not found in graph, selecting first available user." << endl;
        target_user = graph.begin()->first;
    }
    
    cout << "[INFO] Graph initialized with " << graph.size() << " users in the local community." << endl;
    
    const set<string>& target_repos = graph[target_user];
    cout << "\n[TARGET] User: " << target_user << " | Starred Repos: " << target_repos.size() << endl;

    if (target_repos.empty()) {
        cout << "[WARN] Target user has no starred repositories. Cannot compute similarities." << endl;
        return 0;
    }

    vector<pair<double, string>> similarities;
    
    // So sánh Target User với tất cả những người trong cộng đồng 
    for (const auto& pair : graph) {
        const string& other_user = pair.first;
        const set<string>& other_repos = pair.second;
        
        if (other_user == target_user) continue;
        
        double jaccard_score = getJaccardCoefficient(target_repos, other_repos);
        
        // Chỉ cary những người có ít nhất 1 repo chung (Overlap)
        if (jaccard_score > 0) {
            similarities.push_back({jaccard_score, other_user});
        }
    }
    
    sort(similarities.rbegin(), similarities.rend());
    
    cout << "\n[RESULT] Top Link Predictions (Friend Recommendations):" << endl;
    
    if (similarities.empty()) {
        cout << "  -> No users found with shared repository interests." << endl;
    } else {
        int top_k = min(5, (int)similarities.size());
        for (int i = 0; i < top_k; ++i) {
            string suggested_user = similarities[i].second;
            double score = similarities[i].first;
            int common_count = getCommonNeighbors(target_repos, graph[suggested_user]);
            
            cout << "  " << i + 1 << ". " << suggested_user 
                 << "\n     - Jaccard Score : " << fixed << setprecision(4) << score 
                 << "\n     - Shared Repos  : " << common_count << " Repos";
            
            // add thêm chi tiết 1-2 repo 
            vector<string> intersection;
            set_intersection(target_repos.begin(), target_repos.end(),
                             graph[suggested_user].begin(), graph[suggested_user].end(),
                             back_inserter(intersection));
            cout << " (e.g. " << intersection[0];
            if (intersection.size() > 1) cout << ", " << intersection[1] << "...";
            cout << ")" << endl;
        }
    }
    
    cout << "\n[INFO] Analysis complete." << endl;
    return 0;
}