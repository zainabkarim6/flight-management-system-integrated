#ifndef AIRPORTGRAPH_H
#define AIRPORTGRAPH_H

#include <iostream>
#include <fstream>
#include <string>
#include "FlightBST.h"
using namespace std;

const int MAXAIRPORTS = 20;

class AirportGraph
{
private:
    string airports[MAXAIRPORTS];
    int graph[MAXAIRPORTS][MAXAIRPORTS];
    int airportCount;
    int shortestDistance;
    int shortestStops;
    string shortestRoutePath;

    int GetIndex(string name)
    {
        for (int i = 0; i < airportCount; i++)
        {
            if (airports[i] == name)
                return i;
        }
        airports[airportCount] = name;
        airportCount++;
        return airportCount - 1;
    }

    int FindIndex(string name)
    {
        for (int i = 0; i < airportCount; i++)
        {
            if (airports[i] == name)
                return i;
        }
        return -1;
    }

    void DFS(int current, int destination, bool visited[], string path, int stops, int totalDist)
    {
        visited[current] = true;
        path = path + airports[current];

        if (current == destination)
    {
           cout << path << endl;
            if (totalDist < shortestDistance)
    {
              shortestDistance = totalDist;
                shortestStops = stops;
                shortestRoutePath = path;
            }
        }
    else
    {
            path = path + " -> ";
    for (int i = 0; i < airportCount; i++)
            {
                if (graph[current][i] != 0 && !visited[i])
                {
                    DFS(i, destination, visited, path, stops + 1, totalDist + graph[current][i]);
                   }
}
        }

         visited[current] = false;
}

public:
    AirportGraph()
    {
        airportCount = 0;
        for (int i = 0; i < MAXAIRPORTS; i++)
        {
            for (int j = 0; j < MAXAIRPORTS; j++)
{
                graph[i][j] = 0;
            }
}
    }

    bool HasDirectRoute(string a, string b)
      {
        int i = FindIndex(a);
        int j = FindIndex(b);
        if (i == -1 || j == -1)
            return false;

        return graph[i][j] != 0;
             }

    void AddRoute(string a, string b, int distance, bool showMsg = true)
       {
        if (a == b){
            if (showMsg) cout << "Self Route Not Allowed" << endl;
            return;
        }

        int i = GetIndex(a);
        int j = GetIndex(b);
        if (graph[i][j] != 0){

            if (showMsg) cout << "Route Already Exists" << endl;

            return;
        }

        graph[i][j] = distance;
        graph[j][i] = distance;

        if (showMsg) cout << "Route Added Successfully" << endl;
    }

    void DisplayNetwork()
    {
        if (airportCount == 0)
        {
            cout << "No airports in network." << endl;
            return;
        }

        for (int i = 0; i < airportCount; i++)
        {
            cout << airports[i] << " -> ";
            for (int j = 0; j < airportCount; j++)
            {
                if (graph[i][j] != 0)
            {
                    cout << airports[j] << "(" << graph[i][j] << " km) ";
                }
        }
            cout << endl;
        }
    }

    void ReachableAirports(string start)
    {
        int s = FindIndex(start);
        if (s == -1)
        {
            cout << "Airport Not Found" << endl;
            return;
        }

        bool visited[MAXAIRPORTS] = { false };
        int queue[MAXAIRPORTS];
        int front = 0, rear = 0;
        queue[rear++] = s;
        visited[s] = true;

        cout << "Reachable Airports from " << start << ":" << endl;
        while (front < rear)
        {
            int current = queue[front++];
            if (current != s)
                cout << "- " << airports[current] << endl;

            for (int i = 0; i < airportCount; i++)
            {
                if (graph[current][i] != 0 && !visited[i])
                {
                    visited[i] = true;
                    queue[rear++] = i;
}
             }
 }
 }

    void FewestStopsRoute(string source, string destination, Flight* waitingList[] = nullptr, int waitingCount = 0)
    {
        int s = FindIndex(source);
        int d = FindIndex(destination);

        if (s == -1 || d == -1)
        {
            cout << "Airport Not Found" << endl;
            return;
        }

        bool visited[MAXAIRPORTS] = { false };
        int parent[MAXAIRPORTS];
        for (int i = 0; i < MAXAIRPORTS; i++)
        {
            parent[i] = -1;
        }

        int queue[MAXAIRPORTS];
        int front = 0, rear = 0;
queue[rear++] = s;
        visited[s] = true;

        while (front < rear)
        {
            int current = queue[front++];
            for (int i = 0; i < airportCount; i++)
            {
                if (graph[current][i] != 0 && !visited[i])
{
                    visited[i] = true;
                    parent[i] = current;
                    queue[rear++] = i;
                }
                }
        }

        if (!visited[d])
        {
            cout << "No Route Found" << endl;
            return;
        }

        int path[MAXAIRPORTS];
        int count = 0;

        for (int v = d; v != -1; v = parent[v])
    {
            path[count++] = v;
        }

        int totalDistance = 0;
        for (int i = count - 1; i > 0; i--)
        {
            totalDistance += graph[path[i]][path[i - 1]];
        }

        cout << "Fewest Stops Route (" << (count - 1) << " flights, " << totalDistance << " km): ";
        for (int i = count - 1; i >= 0; i--)
        {
            cout << airports[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << endl;

        if (waitingList != nullptr && waitingCount > 0)
        {
            cout << "Waiting flights on each route segment:" << endl;
            for (int i = count - 1; i > 0; i--)
            {
                string legFrom = airports[path[i]];
                string legTo = airports[path[i - 1]];
                cout << "  " << legFrom << " -> " << legTo << ": ";

                bool foundAny = false;
                for (int k = 0; k < waitingCount; k++)
                {
                    if (waitingList[k]->source == legFrom && waitingList[k]->Destination == legTo)
                    {
                        if (foundAny) cout << ", ";
                        cout << "Flight " << waitingList[k]->FlightID;
                        foundAny = true;
                    }
                }
                if (!foundAny)
                    cout << "None";
                cout << endl;
            }
        }
    }

    void AllPossibleRoutes(string source, string destination)
    {
        int s = FindIndex(source);
        int d = FindIndex(destination);

        if (s == -1 || d == -1)
        {
            cout << "Airport Not Found" << endl;
            return;
        }

        bool visited[MAXAIRPORTS] = { false };
        shortestDistance = 999999;
        shortestStops = 0;
        shortestRoutePath = "";

        cout << "All Possible Routes (" << source << " -> " << destination << "):" << endl;
        DFS(s, d, visited, "", 0, 0);

        if (shortestRoutePath != "")
        {
            cout << "* Shortest Distance: " << shortestRoutePath
                 << " (" << shortestStops << " flights, " << shortestDistance << " km)" << endl;
        }
        else
        {
            cout << "No Route Found" << endl;
        }
    }

    void SaveRoutes()
    {
        ofstream fout("routes.txt");
        if (!fout)
        {
            cout << "File Not Found." << endl;
            return;
        }

        for (int i = 0; i < airportCount; i++)
        {
            for (int j = i + 1; j < airportCount; j++)
            {
                if (graph[i][j] != 0)
                {
                    fout << airports[i] << ","
                         << airports[j] << ","
                         << graph[i][j] << endl;
                }
            }
        }

        fout.close();
        cout << "Routes Saved." << endl;
    }

    void LoadRoutes()
    {
        ifstream fin("routes.txt");
        if (!fin)
        {
            cout << "File Not Found." << endl;
            return;
        }

        string a, b;
        int distance;
        while (fin >> a >> b >> distance){
            AddRoute(a, b, distance, false);
        }
        fin.close();
        cout << "Routes Loaded." << endl;
    }
};

#endif
