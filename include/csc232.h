/**
 * CSC232 - Data Structures
 * Missouri State University, Fall 2023
 *
 * @file    csc232.h
 * @author  Jim Daehn <jdaehn@missouristate.edu>
 *          Xander Palermo <ajp2s@login.missouristate.edu>
 * @brief   Macros, libraries and definitions for use in csc232 assignments.
 * @version 1.0.0
 * @date    09/02/2023
 *
 * @copyright Copyright (c) 2023 James R. Daehn
 */

#ifndef MSU_CSC232_H_
#define MSU_CSC232_H_

#define FALSE 0
#define TRUE 1

#define EXECUTE_PREAMBLE TRUE
#define SIMULATE_FUNCTION_IMPLEMENTED TRUE

#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <memory>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "loader.h"
#include "processor.h"
#include "teller.h"


/** Common iostream objects */
using std::cerr;
using std::cin;
using std::cout;
using std::endl;

/** Common iomanip objects */
using std::left;
using std::right;
using std::setprecision;
using std::setw;

/**
 * @brief Common namespace for CSC232 identifiers.
 */
namespace csc232 {
    // Add any user-defined functions prescribed in your assignment below

    class BankSimulation {
    private:
        std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventQueue;
        std::queue<Event> bankLine1;
        std::queue<Event> bankLine2;
        std::queue<Event> bankLine3;
        int currentTime;
        int totalCustomers;
        int totalWaitingTime;

    public:
        BankSimulation() : currentTime(0), totalCustomers(0), totalWaitingTime(0) {}

        /******************************************************
         * @breif Simulates the bank data with 1 teller
         * @param fileName file the bank data is stored in
         ************************************************************/
        void simulateOneTeller(const std::string &fileName) {
            std::cout << "Simulation Begins\n";
            eventQueue = DataLoader::loadEvents(fileName);
            Teller bankTeller1;

            //Problem 7.2
            // stores extra statistics of simulation
            int currentLengthOfLine;
            int maximumLineWait (0);
            float sumOfLengthOfLine(0);
            int maximumLineLength (0);
//
            float waitTime;

            //while there are still events in the line to be processed
            while (!eventQueue.empty()) {

                //debug print statements
//            std::cout << "\n\nCurrent Time: " << currentTime << std::endl;
//            std::cout << "EventQueue Size: " << eventQueue.size() << std::endl;
//            std::cout << "Next Arrival: " << eventQueue.top().time << "\t || \t" << std::endl;
//            std::cout << "Next Event is Arrival: " << eventQueue.top().isArrival << std::endl;

                //if the next event occurs at this time and is an arrival, processes the next event
                //  in the event queue as an arrival
                if (eventQueue.top().time == currentTime && eventQueue.top().isArrival) {
                    processArrival(eventQueue, bankLine1, currentTime);
                } //endif
                //if the next event occurs at this time and is a departure, processes the next event
                //  in the event queue as a departure
                if (eventQueue.top().time == currentTime && !eventQueue.top().isArrival) {
                    bankTeller1.isAvailable = true;
                    processDeparture(eventQueue, bankLine1, currentTime);
                }

                //debug print statement
//          cout<< "Bank Line Size: " << bankLine.size() << std::endl;

                //if the bank teller is available and there is someone waiting to see a bank teller,
                // passes them from the line to the teller
                if (!bankLine1.empty() && bankTeller1.isAvailable) {
                    // cout<<"Customer approaches bank Teller" << std::endl;
                    bankTeller1.isAvailable = false;
                    bankTeller1.eventToBeProcessed = bankLine1.front();
//                assert(bankTeller.eventToBeProcessed.isArrival);
                    bankLine1.pop();
//                cout<< "Bank Line Size: " << bankLine.size() << std::endl;

                    createDeparture(eventQueue, bankTeller1, currentTime, 1);


                    //calculates max line wait here instead of with other statistics for better performance
                    //the person who has waited the longest will be the person who is currently being seen by the bank teller
                    maximumLineWait = std::max(maximumLineWait, bankTeller1.eventToBeProcessed.waitTime);
                }

                //runs calculations of extra statistics
                currentLengthOfLine = bankLine1.size();
                incrementBankLineWaitTime(bankLine1);
                //see line 136 for maximumLineWait Calculations
                sumOfLengthOfLine = (sumOfLengthOfLine + currentLengthOfLine);
                maximumLineLength = std::max(maximumLineLength, currentLengthOfLine);

                //increments wait times and current time
                // NEVER comment these out
                waitTime += bankLine1.size();
                currentTime++;
            } //endwhile


            float avgLengthOfLine = sumOfLengthOfLine / currentTime;
//        cout<< "wait Time " << waitTime << std::endl;


            //prints all statistics to console
            printStatistics(waitTime);
            cout<< "\n--------------------------------------------------------------" << std::endl;

            cout<< "Extra Statistics: " << std::endl;
            cout<< "Maximum Length of Time Waited by a Customer: " << maximumLineWait << std::endl;
            cout<< "Average Length of Line: " << avgLengthOfLine << std::endl;
            cout<< "Maximum Length of Line: " << maximumLineLength << std::endl;






        } //endSimulateOneTeller

        void simulateThreeTellerOneLine(const std::string &fileName) {
            std::cout << "Simulation Begins\n";
            eventQueue = DataLoader::loadEvents(fileName);
            Teller bankTeller1;
            Teller bankTeller2;
            Teller bankTeller3;

//            int maximumLineWait;
//            int avgLengthOfLine;
//            int maximumLineLength;
//
            float waitTime;

            while (!eventQueue.empty()) {
                if (eventQueue.top().time == currentTime && eventQueue.top().isArrival) {
                    processArrival(eventQueue, bankLine1, currentTime);
                } //endif
                if (eventQueue.top().time == currentTime && !eventQueue.top().isArrival) {
                    if (eventQueue.top().whichTeller == 1)
                        bankTeller1.isAvailable = true;
                    else if (eventQueue.top().whichTeller == 2)
                        bankTeller2.isAvailable = true;
                    else // must be 3
                        bankTeller3.isAvailable = true;
                    processDeparture(eventQueue, bankLine1, currentTime);
                    // bankTeller1.isAvailable = true;
                }

//            cout<< "Bank Line Size: " << bankLine.size() << std::endl;

                if (!bankLine1.empty()) {
                    if (bankTeller1.isAvailable) {
                        // cout<<"Customer approaches bank Teller" << std::endl;
                        bankTeller1.isAvailable = false;
                        bankTeller1.eventToBeProcessed = bankLine1.front();
//                assert(bankTeller.eventToBeProcessed.isArrival);
                        bankLine1.pop();
//                cout<< "Bank Line Size: " << bankLine.size() << std::endl;

                        createDeparture(eventQueue, bankTeller1, currentTime, 1);
                    } else if (bankTeller2.isAvailable) {
                        // cout<<"Customer approaches bank Teller" << std::endl;
                        bankTeller2.isAvailable = false;
                        bankTeller2.eventToBeProcessed = bankLine1.front();
//                assert(bankTeller.eventToBeProcessed.isArrival);
                        bankLine1.pop();
//                cout<< "Bank Line Size: " << bankLine.size() << std::endl;

                        createDeparture(eventQueue, bankTeller2, currentTime, 2);
                    } else if (bankTeller3.isAvailable) {
                        // cout<<"Customer approaches bank Teller" << std::endl;
                        bankTeller3.isAvailable = false;
                        bankTeller3.eventToBeProcessed = bankLine1.front();
//                assert(bankTeller.eventToBeProcessed.isArrival);
                        bankLine1.pop();
//                cout<< "Bank Line Size: " << bankLine.size() << std::endl;

                        createDeparture(eventQueue, bankTeller3, currentTime, 2);
                    } // end which teller
                } // end createDeparture

                // TODO: CALC extra statistics




                //increments wait times and current time
                // NEVER comment these out
                waitTime += bankLine1.size();
                currentTime++;
                // end 3 Tellers and 1 bankLine
            }//endwhile
            printStatistics(waitTime);
        }


        //TODO: Finish Implementation
        //unfinished
//        void simulateThreeTellerThreeLine(const std::string &fileName) {
//            std::cout << "Simulation Begins\n";
//            eventQueue = DataLoader::loadEvents(fileName);
//            Teller bankTeller1;
//            Teller bankTeller2;
//            Teller bankTeller3;
//
////            int maximumLineWait;
////            int avgLengthOfLine;
////            int maximumLineLength;
//
//            float waitTime;
//
//            while (!eventQueue.empty()) {
//                // uncomment this section to use 3 Tellers and 3 bankLines (unfinished)
//
//                if (eventQueue.top().time == currentTime && eventQueue.top().isArrival) {
//                    processArrival(eventQueue, bankLine1, currentTime);
//                } //endif
//                if (eventQueue.top().time == currentTime && !eventQueue.top().isArrival) {
//                    if (eventQueue.top().whichTeller == 1)
//                        bankTeller1.isAvailable = true;
//                    else if (eventQueue.top().whichTeller == 2)
//                        bankTeller2.isAvailable = true;
//                    else // must be 3
//                        bankTeller3.isAvailable = true;
//                    processDeparture(eventQueue, bankLine1, currentTime);
//                    // bankTeller1.isAvailable = true;
//                }
//
////            cout<< "Bank Line Size: " << bankLine.size() << std::endl;
//
//                if (!bankLine1.empty()) {
//                    if (bankTeller1.isAvailable) {
//                        // cout<<"Customer approaches bank Teller" << std::endl;
//                        bankTeller1.isAvailable = false;
//                        bankTeller1.eventToBeProcessed = bankLine1.front();
////                assert(bankTeller.eventToBeProcessed.isArrival);
//                        bankLine1.pop();
////                cout<< "Bank Line Size: " << bankLine.size() << std::endl;
//
//                        createDeparture(eventQueue, bankTeller1, currentTime, 1);
//                    } else if (bankTeller2.isAvailable) {
//                        // cout<<"Customer approaches bank Teller" << std::endl;
//                        bankTeller2.isAvailable = false;
//                        bankTeller2.eventToBeProcessed = bankLine1.front();
////                assert(bankTeller.eventToBeProcessed.isArrival);
//                        bankLine1.pop();
////                cout<< "Bank Line Size: " << bankLine.size() << std::endl;
//
//                        createDeparture(eventQueue, bankTeller2, currentTime, 2);
//                    } else if (bankTeller3.isAvailable) {
//                        // cout<<"Customer approaches bank Teller" << std::endl;
//                        bankTeller3.isAvailable = false;
//                        bankTeller3.eventToBeProcessed = bankLine1.front();
////                assert(bankTeller.eventToBeProcessed.isArrival);
//                        bankLine1.pop();
////                cout<< "Bank Line Size: " << bankLine.size() << std::endl;
//
//                        createDeparture(eventQueue, bankTeller3, currentTime, 2);
//                    } // end which teller
//                } // end createDeparture
//
//            // end 3 Tellers and 3 bankLines




            // NEVER comment these out
//            waitTime += bankLine1.size();
//            currentTime++;
//        } //endwhile
//        cout<< "wait Time " << waitTime << std::endl;

//        printStatistics(waitTime);
//    } //endsimulate

};

    // DO NOT Modify anything below this line

    int Preamble(int argc, char *argv[]);

        /**
         * @brief Generate a quasi-random UUID.
         * @return A string representation of a quasi-random UUID.
         */
        std::string GenerateUuid() {
            static std::random_device random_device;
            static std::mt19937 random_number_generator(random_device());

            std::uniform_int_distribution<int> dist(0, 15);

            const char *uuid_alphabet = "0123456789abcdef";
            const bool dash[] = {false, false, false, false, true, false, true, false,
                                 true, false, true, false, false, false, false, false};

            std::string uuid;
            for (bool dash_location: dash) {
                if (dash_location)
                    uuid += "-";
                uuid += uuid_alphabet[dist(random_number_generator)];
                uuid += uuid_alphabet[dist(random_number_generator)];
            }
            return uuid;
        }
    }; // namespace csc232

#endif // MSU_CSC232_H_
