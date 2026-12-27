#ifndef LAB_TELLER_H
#define LAB_TELLER_H

#include <vector>
#include "loader.h"
#include "csc232.h"

struct Teller {
    /******************************
     * @param isAvailable represents if the Teller is currently occuplied with processing an Event
     * @param eventToBeProcessed the Event the Teller is processing
     ********************************/
    bool isAvailable;
    Event eventToBeProcessed;

    Teller() : isAvailable(true), eventToBeProcessed(Event(-1,false)) {};

    //Constructor with Parameters
    Teller(bool availability, Event eventToBeProcessed) : isAvailable(availability), eventToBeProcessed(eventToBeProcessed) {}

    void createDeparture(std::priority_queue<Event, std::vector<Event>,
            std::greater<Event>> &eventPriorityQueue)
    {
        Event customer = eventToBeProcessed;

        // departure time = current time + transaction length
        int departureTime = customer.time + customer.transactionTime;

        // create a new departure event for the customer
        Event departureEvent(departureTime, false);
//        std::cout << "departure queued" << std::endl;

        // add departure event to event queue
        eventPriorityQueue.push(departureEvent);

    }
};




//    int getDepatureTime () {
//        /*****************************
//         * @return an int representation of the time the teller's event is done processing
//         ********************************/
//        return eventProcessing.time + eventProcessing.transactionTime;
//    }
//};



#endif //LAB_TELLER_H