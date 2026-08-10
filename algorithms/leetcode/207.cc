#include <queue>
#include <vector>

bool canFinish(
    int courseCount,
    const std::vector<std::vector<int>>& prerequisites)
{
    std::vector<std::vector<int>> graph(courseCount);
    std::vector<int> indegree(courseCount, 0);

    for (const auto& prerequisite : prerequisites)
    {
        const int course = prerequisite[0];
        const int dependency = prerequisite[1];
        graph[dependency].push_back(course);
        ++indegree[course];
    }

    std::queue<int> ready;
    for (int course = 0; course < courseCount; ++course)
    {
        if (indegree[course] == 0)
        {
            ready.push(course);
        }
    }

    int completed = 0;
    while (!ready.empty())
    {
        const int course = ready.front();
        ready.pop();
        ++completed;

        for (const int next : graph[course])
        {
            if (--indegree[next] == 0)
            {
                ready.push(next);
            }
        }
    }

    return completed == courseCount;
}
