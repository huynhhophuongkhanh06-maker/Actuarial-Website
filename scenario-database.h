#ifndef SCENARIO_DATABASE_H
#define SCENARIO_DATABASE_H

#include "user-scenario.h"
#include <stdexcept>
#include <string>   // Added for std::string compatibility
#include <iostream> // Keep for your terminal X-Ray printing

// 1. The Internal Data Structure (The Node)
struct scenario_node 
{
    user_scenario data;
    scenario_node* next;

    // Constructor to easily spawn a new node in memory
    scenario_node(user_scenario new_data) 
    {
        data = new_data;
        next = nullptr; // Always defaults to null (meaning it's the end of the line)
    }
};

// 2. The Storage Entity (The Linked List)
class scenario_database 
{
private:
    scenario_node* head; // Points to the very first scenario
    int current_size;    // Tracks the total number of active scenarios

public:
    scenario_database() 
    {
        head = nullptr;
        current_size = 0;
    }

    // Destructor: Safely clears memory to prevent memory leaks
    ~scenario_database() 
    {
        scenario_node* current = head;
        while (current != nullptr) 
        {
            scenario_node* next_node = current->next;
            delete current;                          
            current = next_node;                     
        }
    }

    // --- Core Database Operations (Create & Read) ---

    void add(user_scenario new_scenario) 
    {
        scenario_node* new_node = new scenario_node(new_scenario);

        if (head == nullptr) 
        {
            head = new_node;
        } 
        else 
        {
            scenario_node* current = head;
            while (current->next != nullptr) 
            {
                current = current->next;
            }
            current->next = new_node;
        }
        current_size++;
    }

    user_scenario get(int index) 
    {
        if (index < 0 || index >= current_size) 
        {
            throw std::out_of_range("Database error: Scenario index out of bounds!");
        }

        scenario_node* current = head;
        for (int i = 0; i < index; i++) 
        {
            current = current->next;
        }
        
        return current->data;
    }

    int size() 
    {
        return current_size;
    }

};

#endif