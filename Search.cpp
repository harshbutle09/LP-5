#include <iostream>
#include <omp.h>
#include <vector>
#include <queue>
#include <cstdlib>

using namespace std;

// Sequential BFS
void bfs(int start, int n, vector<vector<int>> &adj)
{
    queue<int> q;
    vector<int> vis(n, 0);

    q.push(start);
    vis[start] = 1;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        for (int neighbour : adj[front])
        {
            if (!vis[neighbour])
            {
                vis[neighbour] = 1;
                q.push(neighbour);
            }
        }
    }
}

// Parallel BFS
void bfs_parallel(int start, int n, vector<vector<int>> &adj)
{
    queue<int> q;
    vector<int> vis(n, 0);

    q.push(start);
    vis[start] = 1;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        vector<int> neighbours = adj[front];

#pragma omp parallel for
        for (int i = 0; i < neighbours.size(); i++)
        {
            int neighbour = neighbours[i];

#pragma omp critical
            {
                if (!vis[neighbour])
                {
                    vis[neighbour] = 1;
                    q.push(neighbour);
                }
            }
        }
    }
}


void dfs(int start, int n, vector<vector<int>> &adj, vector<int> &vis)
{
    vis[start] = 1;

    for (int neighbour : adj[start])
    {
        if (!vis[neighbour])
        {
            dfs(neighbour, n, adj, vis);
        }
    }
}

void dfs_parallel(int start, int n, vector<vector<int>> &adj, vector<int> &vis)
{
    vis[start] = 1;

    #pragma omp parallel for
    for (int i = 0; i < adj[start].size(); i++)
    {
        int neighbour = adj[start][i];

    
            if (!vis[neighbour])
            {
                dfs_parallel(neighbour, n, adj, vis);
            }
        
    }
}
int main()
{
    int n = 10000;
    int edges = 50000;

    vector<vector<int>> adj(n);

   
    for (int i = 0; i < edges; i++)
    {
        int u = rand() % n;
        int v = rand() % n;

        if (u != v)
        {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    double start_time, end_time;

    // Sequential BFS timing
    start_time = omp_get_wtime();

    bfs(0, n, adj);

    end_time = omp_get_wtime();

    cout << "Sequential BFS Time: "
         << end_time - start_time
         << " seconds" << endl;

    // Parallel BFS timing
    start_time = omp_get_wtime();

    bfs_parallel(0, n, adj);

    end_time = omp_get_wtime();

    cout << "Parallel BFS Time: "
         << end_time - start_time
         << " seconds" << endl;

    vector<int> vis(n, 0);

    // Sequential DFS timing
    start_time = omp_get_wtime();

    dfs(0, n, adj, vis);

    end_time = omp_get_wtime();

    cout << "Sequential DFS Time: "
         << end_time - start_time
         << " seconds" << endl;
    vector<int> vis2(n, 0);
    // Parallel DFS timing
    start_time = omp_get_wtime();

    dfs_parallel(0, n, adj, vis2);

    end_time = omp_get_wtime();

    cout << "Parallel DFS Time: "
         << end_time - start_time
         << " seconds" << endl;

    return 0;
}