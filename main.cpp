#include <iostream>
#include <string>
#include <chrono>
#include "FlightBST.h"
#include "RunwayQueue.h"
#include "AirportGraph.h"
using namespace std;

class FlightSystem
{
private:
    FlightBST bst;
    RunwayQueue runway;
    AirportGraph network;

public:
    void Startup()
    {
        network.LoadRoutes();
        bst.loadRecords();

        Flight* waiting[MAX];
        int count = 0;
        bst.getWaitingFlights(waiting, count);

        for (int i = 0; i < count; i++)
        {
            runway.RegisterFlight(waiting[i]);
        }
    }

    void AddNewFlight()
    {
        Flight f;
        cout << "Enter Flight ID: ";
        cin >> f.FlightID;

        if (bst.getFlightPointer(f.FlightID) != nullptr)
        {
            cout << "Rejected: Flight ID " << f.FlightID << " already exists." << endl;
            return;
        }

        cout << "Enter Source: ";
        cin >> f.source;
        cout << "Enter Destination: ";
        cin >> f.Destination;

        if (!network.HasDirectRoute(f.source, f.Destination))
        {
            cout << "Rejected: No direct route between " << f.source << " and " << f.Destination << "." << endl;
            Flight* waiting[MAX];
            int count = 0;
            bst.getWaitingFlights(waiting, count);
            network.FewestStopsRoute(f.source, f.Destination, waiting, count);
            return;
        }

        cout << "Enter Airline: ";
        cin >> f.Airline;
        cout << "Enter Departure Time (HH:MM): ";
        cin >> f.DepartureTime;
        cout << "Enter Arrival Time (HH:MM): ";
        cin >> f.ArrivalTime;
        cout << "Enter Duration (hours): ";
        cin >> f.Duration;
        cout << "Enter Ticket Price: ";
        cin >> f.TicketPrice;
        cout << "Enter Status (Scheduled / Delayed / Emergency): ";
        cin >> f.Status;
        cout << "Enter Delay Minutes: ";
        cin >> f.DelayMinutes;

        Flight* ptr = bst.insertFlight(f);
        if (ptr != nullptr &&
            (ptr->Status == "Scheduled" || ptr->Status == "Delayed" || ptr->Status == "Emergency"))
        {
            runway.RegisterFlight(ptr);
        }
    }

    void CancelFlight()
    {
        int id;
        cout << "Enter Flight ID to Cancel: ";
        cin >> id;

        Flight* ptr = bst.getFlightPointer(id);
        if (ptr == nullptr)
        {
            cout << "Flight ID " << id << " not found." << endl;
            return;
        }

        ptr->Status = "Cancelled";
        ptr->FlightScore = 0;
        runway.RemoveFlight(id);
        cout << "Flight " << id << " cancelled and removed from runway queue." << endl;
    }

    void MeasureBSTPerformance()
    {
        int searchID;
        cout << "Enter Flight ID to time search: ";
        cin >> searchID;

        auto start = chrono::high_resolution_clock::now();
        Flight* found = bst.getFlightPointer(searchID);
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

        if (found != nullptr)
            cout << "Flight found! ";
        else
            cout << "Flight not found! ";

        cout << "Time taken by BST Search: " << duration << " nanoseconds" << endl;
    }

    void Menu()
    {
        int choice;
        do
        {
            cout << "\n--- FLIGHT RECORDS (BST) ---" << endl;
            cout << "1. Add Flight" << endl;
            cout << "2. Search Flight" << endl;
            cout << "3. Cancel Flight" << endl;
            cout << "4. Display All Flights" << endl;
            cout << "5. Flights in ID Range" << endl;
            cout << "6. Count per Destination" << endl;

            cout << "--- RUNWAY (PRIORITY QUEUE) ---" << endl;
            cout << "7. Departure Board" << endl;
            cout << "8. Clear Next for Takeoff" << endl;
            cout << "9. Declare Emergency" << endl;
            cout << "10. Report Delay" << endl;

            cout << "--- AIRPORT NETWORK (GRAPH) ---" << endl;
            cout << "11. Add Route" << endl;
            cout << "12. Display Network" << endl;
            cout << "13. Reachable Airports (BFS)" << endl;
            cout << "14. Fewest-Stops Route (BFS)" << endl;
            cout << "15. All Possible Routes (DFS)" << endl;

            cout << endl;
            cout << "16. Measure BST Performance" << endl;
            cout << "0. Save and Exit" << endl;

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                AddNewFlight();
                break;
            case 2:
            {
                int id;

                cout << "Enter Flight ID: ";
                cin >> id;

                bst.searchFlight(id);
                break;
            }
            case 3:
                CancelFlight();
                break;
            case 4:
                bst.displayFlights();
                break;
            case 5:
            {
                int low, high;

                cout << "Enter Min Flight ID: ";
                cin >> low;

                cout << "Enter Max Flight ID: ";
                cin >> high;

                bst.displayIDRange(low, high);
                break;
        }
            case 6:


                bst.displayDestinationCounts();

                break;
            case 7:

                runway.DisplayDepartureBoard();

                break;
            case 8:

                runway.ClearFlightForTakeoff();

                break;
            case 9:
        {
                int id;

                cout << "Enter Flight ID: ";
                cin >> id;

                runway.DeclareEmergency(id);
                break;
            }
            case 10:
        {
                int id, mins;

                cout << "Enter Flight ID: ";
                cin >> id;

                cout << "Enter Delay Minutes: ";
                cin >> mins;

                runway.ReportFlightDelay(id, mins);
                break;
            }
            case 11:
            {
                string a, b;
                int dist;
                cout << "Airport 1: ";
                cin >> a;

                cout << "Airport 2: ";
                cin >> b;

                cout << "Distance (km): ";
                cin >> dist;

                network.AddRoute(a, b, dist);
                break;
            }
            case 12:
                network.DisplayNetwork();
                break;
            case 13:
            {
                string start;
                cout << "Enter Start Airport: ";
                cin >> start;

                network.ReachableAirports(start);
                break;
            }
            case 14:
            {
                string src, dst;

                cout << "Enter Source Airport: ";
                cin >> src;

                cout << "Enter Destination Airport: ";
                cin >> dst;

                Flight* waiting[MAX];
                int count = 0;
                bst.getWaitingFlights(waiting, count);
                network.FewestStopsRoute(src, dst, waiting, count);
                break;
            }
            case 15:
            {
                string src, dst;

                cout << "Enter Source Airport: ";
                cin >> src;

                cout << "Enter Destination Airport: ";
                cin >> dst;

                network.AllPossibleRoutes(src, dst);
                break;
            }
            case 16:
                MeasureBSTPerformance();

                break;
            case 0:
                bst.saveRecords();
                network.SaveRoutes();
                cout << "Saved and Exited." << endl;
                break;
            default:
                cout << "Invalid Choice!" << endl;
            }
        } while (choice != 0);
    }
};

int main()
{
    FlightSystem system;
    system.Startup();
    system.Menu();
    return 0;
}
