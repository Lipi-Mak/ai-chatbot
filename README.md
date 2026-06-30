# AI Chatbot with Persistent Memory (C)

A simple command-line AI chatbot developed in C that learns new responses during conversations and stores them permanently using file handling.

## Overview

This project demonstrates how a chatbot can remember user-provided information by combining linked lists with persistent file storage.

When the chatbot encounters an unknown question, it asks the user to teach it the correct response. The new question-answer pair is immediately added to memory and saved to a file, allowing the chatbot to remember it even after the program is closed and reopened.

Although simple, this project introduces the fundamental concepts behind conversational systems and persistent data storage.


## Features

- Answer previously learned questions
- Learn new responses from users
- Store chatbot knowledge in a text file
- Load previous knowledge at startup
- Dynamic memory allocation using linked lists
- Simple command-line interface


## Technologies Used

- C Programming
- Linked Lists
- Dynamic Memory Allocation
- File Handling
- String Manipulation


## How It Works

1. Load previously saved chatbot knowledge from a text file.
2. Ask the user for a question.
3. Search the linked list for a matching question.
4. If found, display the stored answer.
5. If not found:
   - Ask the user to teach the correct answer.
   - Store it in memory.
6. Save all learned knowledge before exiting.


## Learning Outcomes

This project helped reinforce the following concepts:

- Linked Lists
- Dynamic Memory Allocation
- File Handling
- Structures
- String Functions
- Searching Algorithms
- Modular Programming


## Author

**Lipi Makwana**

Computer Science & Engineering Student
