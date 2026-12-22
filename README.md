# Queue Line Management System – C++

### A reusable ticket-based queue management system built with object-oriented programming and STL containers.

## Overview

This project implements a ticket-based queue management system in C++.

It provides a structured way to organize waiting clients, issue sequential tickets, track waiting and served clients, and estimate service times.

The system uses a configurable ticket prefix and average service duration to manage queue operations.

## Features

### 1. Ticket Management

- Issue sequentially numbered tickets.
- Assign a configurable prefix to each ticket.
- Generate unique ticket identifiers within the queue.
- Record the date and time when each ticket is issued.
- Display individual ticket information.

### 2. Queue Operations

- Add new tickets to the waiting queue.
- Identify the next client to be served.
- Serve the next client by removing the front ticket.
- Track the number of waiting clients.
- Calculate the number of served clients.
- Preserve the original queue when displaying ticket information.

### 3. Service Time Estimation

- Configure the average service time per client.
- Record the number of clients waiting when a ticket is issued.
- Calculate the expected waiting time for each ticket.
- Display the estimated waiting time in minutes.

### 4. Queue Visualization

- Display general queue information.
- Display all currently waiting tickets.
- Print tickets in right-to-left order.
- Print tickets in left-to-right order.
- Display individual ticket details, including ticket number, issue time, and estimated service time.

## Technical Implementation

### clsQueueLine

The main class responsible for managing the queue and its operations.

**Responsibilities:**

- Maintain the ticket counter.
- Store the queue prefix and average service time.
- Issue new tickets.
- Track waiting and served clients.
- Identify and serve the next client.
- Display queue information and ticket lists.

### clsTicket

A nested class inside `clsQueueLine` that represents an individual ticket.

**Stored Information:**

- Ticket number.
- Ticket prefix.
- Ticket issue date and time.
- Number of clients waiting when the ticket was issued.
- Average service time.

**Responsibilities:**

- Generate the complete ticket number.
- Calculate the expected service time.
- Display ticket information.

## Data Structures

The implementation uses two STL containers:

### 1. std::queue

Used to maintain tickets in First-In, First-Out (FIFO) order.

- New tickets are added using `push()`.
- The next ticket is accessed using `front()`.
- Served tickets are removed using `pop()`.
- The number of waiting clients is obtained using `size()`.

### 2. std::stack

Used to reverse the display order of tickets when printing the queue from left to right.

The original queue is copied into a temporary queue and then transferred into a stack to reverse its order without modifying the actual waiting line.

## Key Programming Concepts

- Object-Oriented Programming.
- Classes and nested classes.
- Encapsulation.
- Constructors and object initialization.
- STL containers: `queue` and `stack`.
- FIFO (First-In, First-Out) principles.
- Temporary copies of data structures.
- String manipulation and ticket identification.
- Date and time handling.
- Service time calculations.

## Dependencies

**Language:** C++

**Standard Libraries:**
- `<iostream>`
- `<string>`
- `<queue>`
- `<stack>`

**Custom Dependency:**
- `clsDate.h` – Provides system date and time information.

## What This Is Not

This implementation is not a complete enterprise queue management platform.

It is a reusable C++ implementation demonstrating how object-oriented design and standard data structures can be combined to manage ticket-based waiting lines and service operations.
