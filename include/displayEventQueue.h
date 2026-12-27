/**
 * CSC232 - Data Structures
 * Missouri State University, Fall 2023
 *
 * @file    displayEventQueue.h
 * @author  Xander Palermo <ajp2s@login.missouristate.edu>
 * @brief   Displays an Event Queue
 * @version 1.0.0
 * @date    09/02/2023
 *
 * @copyright Copyright (c) 2023 James R. Daehn
 */

#ifndef LAB_DISPLAYEVENTQUEUE_H
#define LAB_DISPLAYEVENTQUEUE_H

#include <stack>
#include "loader.h"
#include "csc232.h"


void displayEventQueue (std::priority_queue<Event,
                        std::vector<Event>, std::greater<Event>> eventPriorityQueue) {
    /****************************************
     * @brief creates a copy of eventPriorityQueue and prints it to the console
     * @param eventPriorityQueue eventPriorityQueue to be displayed
     * @pre eventPriorityQueue is not empty         (eventPriorityQueue.empty() != 1)
     *****************************************/
    cout<< "=========================================================" << std::endl;
    cout<< "Displaying Event Queue:" << std::endl;
    cout<< "-----------------------------------------------------------" << std::endl;


    int eventsToBeDisplayed = eventPriorityQueue.size();
    for (int printIndex = 0; printIndex < eventsToBeDisplayed; printIndex++) {
        cout<< eventPriorityQueue.top().toString() << std::endl;
        eventPriorityQueue.pop();
    }

    cout<< "-----------------------------------------------------------" << std::endl;
    cout<< "Displaying Event Queue Complete" << std::endl;
    cout<< "=========================================================\n\n" << std::endl;


}

#endif //LAB_DISPLAYEVENTQUEUE_H
