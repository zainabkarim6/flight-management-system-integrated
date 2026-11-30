#ifndef RUNWAYQUEUE_H
#define RUNWAYQUEUE_H

#include <iostream>
#include "FlightBST.h"
using namespace std;

const int MAX = 50;

class RunwayQueue
{
private:
    Flight* A[MAX];
    int length;

    int left(int i) {

        return 2 * i;
        }
    int right(int i) {

        return 2 * i + 1; }
    int parent(int i) {
        return i / 2;
         }

    void swap(int a, int b)
    {
Flight* temp = A[a];

        A[a] = A[b];
        A[b] = temp;
    }


    bool HasHigherPriority(Flight* f1, Flight* f2)
    {
        if (f1->FlightScore != f2->FlightScore)

            return f1->FlightScore > f2->FlightScore;

        if (f1->DepartureTime != f2->DepartureTime)

           return f1->DepartureTime < f2->DepartureTime;

        return f1->FlightID < f2->FlightID;
    }

    void HeapifyDown(int i)
    {


        int l = left(i);
        int r = right(i);
        int largest = i;

        if (l <= length && HasHigherPriority(A[l], A[largest]))
            largest = l;

        if (r <= length && HasHigherPriority(A[r], A[largest]))
            largest = r;

        if (largest != i)
        {
            swap(i, largest);
        HeapifyDown(largest);
    }
    }

    void HeapifyUp(int i)
    {
        while (i > 1 && HasHigherPriority(A[i], A[parent(i)]))
            {
             swap(i, parent(i));
            i = parent(i);
    }
    }

public:
    RunwayQueue()
{
        length = 0;
    }

    bool DuplicateFlightID(int id)
{
        for (int i = 1; i <= length; i++)
    {
            if (A[i]->FlightID == id)
                return true;
        }
        return false;
}
    void RegisterFlight(Flight* f)
    {
        if (f == nullptr)
            return;

        if (DuplicateFlightID(f->FlightID))
    {

            cout << "Flight already in runway queue." << endl;


            return;
        }

        if (length == MAX - 1)
        {

cout << "Runway Queue is Full!" << endl;

            return;
        }

        length++;
        A[length] = f;

        HeapifyUp(length);
    }

    void ClearFlightForTakeoff()
    {
        if (length == 0)
        {

cout << "No waiting flights on the runway." << endl;


          return;
        }

        Flight* nextFlight = A[1];
        nextFlight->Status = "Departed";
        nextFlight->FlightScore = 0;

        A[1] = A[length];
        length--;

        if (length > 0)
            HeapifyDown(1);

     cout << "Cleared for Takeoff: Flight ID " << nextFlight->FlightID << endl;
    }

    void DeclareEmergency(int id)
    {
        for (int i = 1; i <= length; i++)
        {
            if (A[i]->FlightID == id)
            {
                A[i]->Status = "Emergency";
                A[i]->UpdateScore();
                HeapifyUp(i);

                cout << "Emergency declared for Flight " << id << "!" << endl;

                return;

}
                }
        cout << "Waiting flight not found in runway queue." << endl;
        }

    void ReportFlightDelay(int id, int mins)
    {
        for (int i = 1; i <= length; i++)
{

if (A[i]->FlightID == id)
            {
                A[i]->DelayMinutes += mins;
                if (A[i]->Status != "Emergency")
                    A[i]->Status = "Delayed";
                A[i]->UpdateScore();
                HeapifyUp(i);

cout << "Delay updated for Flight " << id << "!" << endl;


                return;
            }
        }
        cout << "Waiting flight not found in runway queue." << endl;
    }

    void RemoveFlight(int id)
    {
for (int i = 1; i <= length; i++)
        {
            if (A[i]->FlightID == id)
            {
                A[i] = A[length];
                length--;
                if (i <= length)
                {
                    HeapifyUp(i);
                    HeapifyDown(i);
                }
                return;
    }
        }
    }

    void DisplayDepartureBoard()
    {
        if (length == 0)
        {
            cout << "Departure Board is empty." << endl;

            return;


        }


        Flight* temp[MAX];
        int tempLen = length;
        for (int i = 1; i <= length; i++)
            temp[i] = A[i];

        cout << " DEPARTURE BOARD" << endl;
        int position = 1;
        while (tempLen > 0)
        {

            int best = 1;
            for (int j = 2; j <= tempLen; j++)
            {
                if (HasHigherPriority(temp[j], temp[best]))
                    best = j;
            }

          cout << position << ". ID: " << temp[best]->FlightID;
cout << "  Route: " << temp[best]->source << " to " << temp[best]->Destination;
cout << " Status: " << temp[best]->Status << endl;

            temp[best] = temp[tempLen];
            tempLen--;
            position++;
        }

    }
};

#endif
