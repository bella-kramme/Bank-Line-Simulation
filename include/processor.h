#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <vector>
#include <array>
#include "csc232.h"
#include "teller.h"

void processArrival(std::priority_queue<Event, std::vector<Event>,
        std::greater<>> eventPriorityQueue,std::queue<Event> bankLine, int curTime);
void processDeparture(std::priority_queue<Event,
        std::vector<Event>, std::greater<>> eventPriorityQueue, std::queue<Event> bankLine, int curTime);
void displayEvent(Event thisEvent, int curTime);

int numArrivals = 0;


/**
 * Processes an arrival event. Called by the simulate() function in namespace csc232
 * whenever the top event in eventQueue is an arrival event.
 * @param arrivalEvent the arrival event being processed.
 * @param eventPriorityQueue the current event queue.
 * @param bankLine the current bank line.
 * @pre the top event in eventPriorityQueue is an arrival event.
 * @post the top event in eventPriorityQueue is removed and pushed into the bankLine,
 * text is put into the stream, numArrivals is increased by 1, and the top event's transaction time
 * is added to totalTimeSpentWaiting.
 */
void processArrival(std::priority_queue<Event, std::vector<Event>,
        std::greater<Event>> &eventPriorityQueue,std::queue<Event> &bankLine, int curTime)
{
    // pop the first customer (should be this arrival event) off the priority queue
    Event customer = eventPriorityQueue.top();
    eventPriorityQueue.pop();
    bankLine.push(customer);

    numArrivals++;

    displayEvent(customer, curTime);
}

/**
 *
 * @param eventPriorityQueue
 * @param bankTeller
 * @param currentTime
 * @pre
 * @post
 */
void createDeparture(std::priority_queue<Event, std::vector<Event>,
        std::greater<Event>> &eventPriorityQueue, Teller bankTeller, int currentTime,
        int whichTeller)
{
    Event customer = bankTeller.eventToBeProcessed;

    // departure time = current time + transaction length
    int departureTime = currentTime + customer.transactionTime;

    // create a new departure event for the customer
    Event departureEvent(departureTime, false);
//        std::cout << "departure queued" << std::endl;

    departureEvent.whichTeller = whichTeller;

    // add departure event to event queue
    eventPriorityQueue.push(departureEvent);

}

/**
 * Processes a departure event.
 * @param departureEvent the departure event being processed. Called by the simulate() function in namespace csc232
 * whenever the top event in eventQueue is an departure event.
 * @param eventPriorityQueue the current event queue.
 * @param bankLine the current bank line.
 * @pre the top event in eventPriorityQueue is a departure event.
 * @post the top event in eventPriorityQueue is removed, and text is put into the stream.
 */
void processDeparture(std::priority_queue<Event,
        std::vector<Event>, std::greater<Event>> &eventPriorityQueue,
                      std::queue<Event> &bankLine, int curTime)
{
    // pop the first customer (should be this departure event) off the priority queue
    Event customer = eventPriorityQueue.top();
    eventPriorityQueue.pop();
    displayEvent(customer, curTime);
}

/**
 * Displays an event being processed.
 * @param thisEvent the event to be displayed.
 * @post text is put into the stream.
 */
void displayEvent(Event thisEvent, int curTime)
{
    if(thisEvent.isArrival && curTime < 10)
        std::cout << "Processing an arrival event at time:   " << thisEvent.time << "\n";
    else if(thisEvent.isArrival)
        std::cout << "Processing an arrival event at time:  " << thisEvent.time << "\n";
    else if(!thisEvent.isArrival && curTime < 10)
        std::cout << "Processing a departure event at time:  " << thisEvent.time << "\n";
    else
        std::cout << "Processing a departure event at time: " << thisEvent.time << "\n";
}


/**
 * Prints the statistics of the simulation at the end.
 */
void printStatistics(float waitTime)
{
    std::cout << "Simulation Ends\n\nFinal Statistics:\n";
    std::cout << "\tTotal number of people processed: " << numArrivals << "\n";
    std::cout << "\tTotal wait time: " << waitTime << "\n"; // for debugging
//    std::cout << "\tTotal number of time spent waiting: " <<
//        waitTime << "seconds\n"; // delete in final product; for debugging
    std::cout << "\tAverage amount of time spent waiting: " << waitTime / numArrivals << "\n";
}



/****************************************
 * Increments how long everyone in a bankLine has been waiting
 * @param bankLine the bank line being modified
 * @return void - modifies bankLine directly
 ********************************************************/
void incrementBankLineWaitTime (std::queue<Event> &bankLine) {
    int bankLineSize;
    bankLineSize = bankLine.size();
//    std::cout<< "bankline size" << bankLineSize << std::endl;

    //Base Cases to Save on Resources
    if (bankLineSize==0)
        return;
    if (bankLineSize==1) {
        bankLine.front().waitTime++;
        return;
    }

    //creates a temporary queue to hold the Events being modified
    // (since a queue can only access the first entry)
    std::queue<Event> temporary;
    while (!bankLine.empty()) {
        bankLine.front().waitTime++;
        temporary.push(bankLine.front());
        bankLine.pop();
    }

    while (!temporary.empty()) {
        bankLine.push(temporary.front());
        temporary.pop();
    }


}


#endif // PROCESSOR_H