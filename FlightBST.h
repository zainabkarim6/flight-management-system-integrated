#ifndef FLIGHTBST_H
#define FLIGHTBST_H

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

enum RelationType { LESS, GREATER, EQUAL };

class Flight
{
public:
    int FlightID;
    string source;
    string Destination;
    string Airline;
    string DepartureTime;
    string ArrivalTime;
    double Duration;
    double TicketPrice;
    string Status;
    int DelayMinutes;
    int FlightScore;

    Flight()
    {
        FlightID = 0;
        Duration = 0.0;
        TicketPrice = 0.0;
        DelayMinutes = 0;
        FlightScore = 0;
    }

  
    void UpdateScore()
    {
        int delay = DelayMinutes;
        if (delay > 99)
            delay = 99;

        if (Status == "Emergency")
            FlightScore = 300 + delay;
        else if (Status == "Delayed")
            FlightScore = 200 + delay;
        else if (Status == "Scheduled")
            FlightScore = 100 + delay;
        else
            FlightScore = 0; 
    }

    RelationType ComparedTo(Flight f) const
    {
        if (FlightID < f.FlightID)
            return LESS;
        else if (FlightID > f.FlightID)
            return GREATER;
        else
            return EQUAL;
    }

    void print() const
    {
        cout << "Flight ID: " << FlightID << endl;
        cout << "Source: " << source << endl;
        cout << "Destination: " << Destination << endl;
        cout << "Airline: " << Airline << endl;
        cout << "Departure Time: " << DepartureTime << endl;
        cout << "Arrival Time: " << ArrivalTime << endl;
        cout << "Duration: " << Duration << " hrs" << endl;
        cout << "Ticket Price: " << TicketPrice << endl;
        cout << "Status: " << Status << endl;
        cout << "Delay Minutes: " << DelayMinutes << endl;
        cout << "Priority Score: " << FlightScore << endl;
       
    }
};

class Node
{
public:
    Flight data;
    Node* left;
    Node* right;

    Node(Flight f)
    {
        data = f;
        left = nullptr;
        right = nullptr;
    }
};

class FlightBST
{
private:
    Node* root;

    Node* Insertion(Node* current, Flight f)
    {
        if (current == nullptr)
            return new Node(f);

        if (f.FlightID < current->data.FlightID)
            current->left = Insertion(current->left, f);
        else if (f.FlightID > current->data.FlightID)
            current->right = Insertion(current->right, f);

        return current;
    }

    Node* Search(Node* current, int ID)
    {
        if (current == nullptr)
            return nullptr;

        if (ID == current->data.FlightID)
            return current;

        if (ID < current->data.FlightID)
            return Search(current->left, ID);

        return Search(current->right, ID);
    }

    Node* Min(Node* current)
    {
        while (current && current->left)
            current = current->left;
        return current;
    }

    Node* Deletion(Node* current, int ID)
    {
        if (current == nullptr)
            return nullptr;

        if (ID < current->data.FlightID)
            current->left = Deletion(current->left, ID);
        else if (ID > current->data.FlightID)
            current->right = Deletion(current->right, ID);
        else
        {
            if (current->left == nullptr)
            {
                Node* temp = current->right;
                delete current;
                return temp;
            }
            else if (current->right == nullptr)
            {
                Node* temp = current->left;
                delete current;
                return temp;
            }

            Node* temp = Min(current->right);
            current->data = temp->data;
            current->right = Deletion(current->right, temp->data.FlightID);
        }
        return current;
    }

    void Inorder(Node* current)
    {
        if (current != nullptr)
        {
            Inorder(current->left);
            current->data.print();
            Inorder(current->right);
        }
    }

    
    void RangeQuery(Node* current, int low, int high, bool& found)
    {
        if (current == nullptr)
            return;

        if (current->data.FlightID > low)
            RangeQuery(current->left, low, high, found);

        if (current->data.FlightID >= low && current->data.FlightID <= high)
        {
            current->data.print();
            found = true;
        }

        if (current->data.FlightID < high)
            RangeQuery(current->right, low, high, found);
    }

   
    void CountDestinations(Node* current, string dests[], int counts[], int& totalDests)
    {
        if (current == nullptr)
            return;

        CountDestinations(current->left, dests, counts, totalDests);

        bool found = false;
        for (int i = 0; i < totalDests; i++)
        {
            if (dests[i] == current->data.Destination)
            {
                counts[i]++;
                found = true;
                break;
            }
        }
        if (!found)
        {
            dests[totalDests] = current->data.Destination;
            counts[totalDests] = 1;
            totalDests++;
        }

        CountDestinations(current->right, dests, counts, totalDests);
    }

    
    void CollectWaiting(Node* current, Flight* arr[], int& count)
    {
        if (current == nullptr)
            return;

        CollectWaiting(current->left, arr, count);

        if (current->data.Status == "Scheduled" ||
            current->data.Status == "Delayed" ||
            current->data.Status == "Emergency")
        {
            arr[count] = &(current->data);
            count++;
        }

        CollectWaiting(current->right, arr, count);
    }

    void SaveToFile(Node* current, ofstream& file)
    {
        if (current != nullptr)
        {
            SaveToFile(current->left, file);

            file << current->data.FlightID << ","
                 << current->data.source << ","
                 << current->data.Destination << ","
                 << current->data.Airline << ","
                 << current->data.DepartureTime << ","
                 << current->data.ArrivalTime << ","
                 << current->data.Duration << ","
                 << current->data.TicketPrice << ","
                 << current->data.Status << ","
                 << current->data.DelayMinutes << ","
                 << current->data.FlightScore << endl;

            SaveToFile(current->right, file);
        }
    }

public:
    FlightBST()
    {
        root = nullptr;
    }


    Flight* insertFlight(Flight f)
    {
        if (Search(root, f.FlightID) != nullptr)
        {
            cout << "Error: Flight ID already exists." << endl;
            return nullptr;
        }

        f.UpdateScore();
        root = Insertion(root, f);
        cout << "Flight added successfully!" << endl;

        Node* node = Search(root, f.FlightID);
        return &(node->data);
    }

    Flight* getFlightPointer(int ID)
    {
        Node* found = Search(root, ID);
        if (found == nullptr)
            return nullptr;
        return &(found->data);
    }

    void searchFlight(int ID)
    {
        Node* found = Search(root, ID);
        if (found == nullptr)
        {
            cout << "Flight not found." << endl;
            return;
        }
        found->data.print();
    }

    void deleteFlight(int ID)
    {
        if (Search(root, ID) == nullptr)
        {
            cout << "Flight not found." << endl;
            return;
        }
        root = Deletion(root, ID);
        cout << "Flight deleted successfully!" << endl;
    }

    void displayFlights()
    {
        if (root == nullptr)
        {
            cout << "No flights available." << endl;
            return;
        }
        Inorder(root);
    }

    void displayIDRange(int low, int high)
    {
        if (root == nullptr)
        {
            cout << "No flights available." << endl;
            return;
        }
        bool found = false;
        cout << "Flights with ID between " << low << " and " << high << ":" << endl;
        RangeQuery(root, low, high, found);
        if (!found)
            cout << "No flights found in this range." << endl;
    }

    void displayDestinationCounts()
    {
        if (root == nullptr)
        {
            cout << "No flights available." << endl;
            return;
        }
        string dests[50];
        int counts[50] = {0};
        int totalDests = 0;

        CountDestinations(root, dests, counts, totalDests);

        cout << "Flight Count per Destination:" << endl;
        for (int i = 0; i < totalDests; i++)
        {
            cout << dests[i] << ": " << counts[i] << endl;
        }
    }

    void getWaitingFlights(Flight* arr[], int& count)
    {
        count = 0;
        CollectWaiting(root, arr, count);
    }

    void saveRecords()
    {
        ofstream file("flights.txt");
        if (!file)
        {
            cout << "Could not open flights.txt for saving!" << endl;
            return;
        }
        SaveToFile(root, file);
        file.close();
        cout << "Flights saved to flights.txt." << endl;
    }

    void loadRecords()
    {
        ifstream file("flights.txt");
        if (!file)
        {
            cout << "flights.txt not found!" << endl;
            return;
        }

        Flight f;
        char comma;
        while (file >> f.FlightID >> comma)
        {
            getline(file, f.source, ',');
            getline(file, f.Destination, ',');
            getline(file, f.Airline, ',');
            getline(file, f.DepartureTime, ',');
            getline(file, f.ArrivalTime, ',');
            file >> f.Duration >> comma >> f.TicketPrice >> comma;
            getline(file, f.Status, ',');
            file >> f.DelayMinutes >> comma >> f.FlightScore;

            root = Insertion(root, f);
        }

        file.close();
        cout << "Flights loaded successfully!" << endl;
    }
};

#endif
