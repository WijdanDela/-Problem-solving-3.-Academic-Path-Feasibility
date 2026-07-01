#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> indegree(numCourses, 0);

    // Build the graph
    for (auto pre : prerequisites) {
        int course = pre[0];
        int prerequisite = pre[1];

        graph[prerequisite].push_back(course);
        indegree[course]++;
    }

    queue<int> q;

    // Add all courses with no prerequisites
    for (int i = 0; i < numCourses; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    int completedCourses = 0;

    // Topological Sort (BFS)
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        completedCourses++;

        for (int nextCourse : graph[current]) {
            indegree[nextCourse]--;

            if (indegree[nextCourse] == 0) {
                q.push(nextCourse);
            }
        }
    }

    return completedCourses == numCourses;
}

int main() {

    // Example 1
    int numCourses1 = 2;
    vector<vector<int>> prerequisites1 = {
        {1, 0}
    };

    cout << "Example 1: ";
    if (canFinish(numCourses1, prerequisites1))
        cout << "true";
    else
        cout << "false";

    cout << endl;

    // Example 2
    int numCourses2 = 2;
    vector<vector<int>> prerequisites2 = {
        {1, 0},
        {0, 1}
    };

    cout << "Example 2: ";
    if (canFinish(numCourses2, prerequisites2))
        cout << "true";
    else
        cout << "false";

    cout << endl;

    return 0;
}