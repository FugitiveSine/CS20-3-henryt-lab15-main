[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/4hAMXJ38)
# Homework 3

## How To Run Our Code


### Start Here
* In order to start up the program you have to first run:
```
vscode->/filepath (main) $ make run
```
Then you are provided a couple of options of what to run.
```
1) Run Tests
2) Run Program
Enter Option:
```
1. Run Tests
   - This option provides more options of the types of tests to run.
   - The USPS tests, processes 10, 100, 1,000, 10,000, 100,000 orders with a timer.
   - The Hash Table option tests the methods of the Hash Table
   - Enter the number you wish to run (1, 2, 3, 4).
    ```
    1) USPS Simulator Hash
    2) USPS Simulator Sequential
    3) USPS Simulator Binary
    4) Hash Table
    Enter Option:
    ```
2. Run Program
   - This option allows you to specify the number of addresses, dictionary implementation, and if you want the actions of the program to be printed.
   ```
   How many adresses should be processed?
   What kind of dictionary implementation do you want? 1) Hash, 2) Sequential, 3) Binary: 
   Would you like the actions to be printed? (y/n): 
   ```
### Example Output:
```
vscode->/filepath (main) $ make run

Welcome to the program! Please enter a number.
1) Run Tests
2) Run Program
Enter Option: 1

Which tests would you like to run?
1) USPS Simulator Hash
2) USPS Simulator Sequential
3) USPS Simulator Binary
4) Hash Table 
Enter Option: 2

10       Processes, Time(ms): 1 (0.001 seconds)
100      Processes, Time(ms): 0 (0 seconds)
1,000    Processes, Time(ms): 9 (0.009 seconds)
10,000   Processes, Time(ms): 657 (0.657 seconds)
100,000  Processes, Time(ms): 63341 (63.3 seconds)
```


## Overview

In the recent past, the United States Postal Service has provided an opportunity where each US household
(identified by a street address)
can order up to $N$ free at-home COVID testing kits.
You will use a `Dictionary` in a computer program
that manages the orders and keeps track of the number of kits delivered to each address.
The orders are stored in data/orders100k.csv.

In lecture, we learned of three high-level ways to implement the `Dictionary` ADT:
1. Sequential search on an unsorted list of Records
2. Binary search on a sorted list of Records
3. Hashing

The different methods had different asymptotic complexities.
In this homework, you will compare methods (1) and (3)
to see how they affect performance as the problems scale, in practice.

There are 5 main parts to this Homework:
* 1 - Implement and test the Dictionaries
* 2A - Implement the USPS simulator
* 2B - Implement a main function to tie everything together
* 3 - Perform timing benchmarks and summarize your results
* 4 - Document how to run your code to reproduce your results

See also the Grading Criteria at the end.

## Part 1: Dictionary Implementations

We're focusing on two subclasses of the `Dictionary` ADT:
* The Open Hash Table data structure (Lab 15).
* An Array-Based Dictionary that uses sequential search.

For the former, you must do Lab 15 and copy the completed file over.
For the latter, I have provided it for you: see UnsortedArrayDictionary.hpp.

You also need to include tests for your `HashTableOpen` class
to make sure your implementation works
**before** you try to use it in a more complicated program!
If you wrote something in a function to handle different scenarios
or edge cases, make sure to have a test that confirms
those cases work as you intended.

### Notes

* Your implementations need to `throw` exceptions when they cannot complete their tasks:
    - `find` and `remove`: if the key is not present
    - `insert`: if the key is already present 
* When writing tests, make individual functions that test seperate scenarios.
    - You will want to make sure there is a way to run all the tests from your eventual `main` program,
      and you will want to make it easy to tell whether the tests pass.
    - You may take inspiration from how I structured tests in Lab 12 and HW 2, for example.


## Part 2A: USPS Simulator

You will need to implement a "USPS Simulator."
It will process a bunch of `COVIDTestOrder` objects
(See COVIDTestOrder.hpp/.cpp)
that represent someone ordering a specific number of test kits to their address.
You will need to look at one order at a time and decide what to do about it,
using a `Dictionary` to keep track of how many test kits
each address has ordered.
The logic should be as follows:
* Each street address is allowed **at most 4 test kits total**. This can be spread across multiple orders.
* When an order comes in for a street address, you should check the Dictionary to see how many they've already ordered.
    * If the new total will be <= 4, accept the order and update the Dictionary
    * Otherwise, reject the order and do not update the Dictionary

You will have to decide exactly how you want to engineer this:
A function? A collection of functions? A class?
However you decide to do it, it needs to be a little bit modular.
Make it so that the person running your simulator can specify three things:
* Which `COVIDTestOrder` objects it should be processing.
* Which kind of `Dictionary` implementation to use.
* Whether to `cout` all the actions it's taking, or silently complete its task.

### Notes

* You should read Part 2B before deciding exactly how you want to do this Part.
* `cout` "the actions it's taking" refers to whether it should accept or reject an order;
  see the Sample Output below.
    - In a later part of the assignment, we will measure how long the `Dictionary` implementations take to run.
    - `cout` is *very* slow, comparitively, which is why we want to have a way to disable seeing those messages.
* `find` will `throw` an exception when the key isn't found. You will need to catch this exception
      in your code as part of handling the first order for any particular street address.
* Updating a record requires `find`ing the existing value, `remove`ing that record, and then `insert`ing the new value for that key.
* Do you want to hard-code the number 4 everywhere?
  You should make the maximum number of a test kits constant or variable somewhere--that way it's easy to change!
* A `Dictionary` pointer variable, such as `Dictionary *dict` can point to *any* `Dictionary` subclass.
    - For example, you could set `dict = new HashTableOpen(/*arguments*/)`
      or `dict = new UnsortedArrayDictionary(/*arguments*/)`.
    - You may want to use this idea as part of how you let someone specify
      which kind of `Dictionary` implementation to use.
* Tip: maybe the person using your simulator code can pass it a
  `std::queue<COVIDTestOrder>` reference which contains the orders.

### Sample Output

When you have a main program that lets you run the simulator (Part 2B),
the first 10 orders should result in the following actions:

```
#1 accepted: 4 kits to 948 Cliff Ln, Union City 95533 (4 total)
#2 accepted: 1 kits to 4262 5th St, Mountain View 29818 (1 total)
#3 accepted: 4 kits to 842 60th Ave, Oakland 68088 (4 total)
#4 accepted: 1 kits to 923 7th St, Emeryville 68284 (1 total)
#5 accepted: 2 kits to 1630 4th St, Milpitas 29706 (2 total)
#6 accepted: 2 kits to 4262 5th St, Mountain View 29818 (3 total)
#7 accepted: 3 kits to 8529 Violet Rd, Fremont 90880 (3 total)
#8 REJECTED: 4 kits to 923 7th St, Emeryville 68284 (1 already)
#9 REJECTED: 5 kits to 9160 3rd St, Sunnyvale 30057 (0 already)
#10 accepted: 2 kits to 1630 4th St, Milpitas 29706 (4 total)
```

I have included enough details above for you to check a lot of your logic;
You are not required to format your output exactly this way.
Note the same addresses occur in lines 2 and 6, in lines 4 and 8, and in lines 5 and 10.


## Part 2B: The Main Program

Once you have the USPS simulator written, it's time to stress-test it!
You'll need to write a main program that does many things:
* Lets the user specify whether to run your unit tests or run the actual program,
* Reads data from the file data/orders100k.csv and stores it somewhere for the simulator to use,
* Calls the simulator under various conditions (see below),
* Times how long it takes to process $N$ orders in your simulator:
  this is the most important data for our experiments.
  See Timer.hpp/.cpp

If you have not already noticed it while working on Part 2A,
you will encounter an error or two when you try to make Dictionaries
with `StreetAddress` keys. This is normal.
If you cannot figure out what you need to add to your code to resolve it, ask on Piazza!

Once everything is in place, you will need to run experiments on all combinations of:
* Two `Dictionary` implementations: Open Hashing versus Array-Based Sequential Search.
* The first $M$ orders in the data file, for each of $M = 10, 100, 1000, 10000, 100000$.

### Notes

* I'm assuming you have written code that reads from files before.
  If you have not, you can do your own research, or you can ask about it on Piazza!
* If you use `getline` to get `string` lines from the file,
  you can pass such a string directly to the overloaded `COVIDTestOrder` constructor.
* When timing how long it takes your simulator to run,
  make sure you are excluding operations that do not directly relate
  to the code that is handling the USPS logic.
  Most notably:
  * do not include the time it takes to read the data from the file.
  * do not `cout` the actions the simulator is making
* Break your code into multiple functions, as makes sense.
    * A good rule of thumb is that each function should be responsible for one single thing.
    * If you make a function that reads $N$ lines from data/orders100k.csv and stores it in a datastructure,
      write a test and make sure that function seems to work!
    * **It will be much easier to test and debug your code if you break it down into small parts.**
* You will have to add a way to hash `StreetAddress` objects.
  Try to make a good hash function!
* The 100,000 orders might take a while to complete! You could be waiting for a minute or two.
* Use an open hash table with `2 * M` slots for an experiment with $M$ orders.


## Part 3: Analysis

After you've coded everything and are able to run the experiments,
fill out the results.txt file.
In particular, you are required to:
* Report the run time (in milliseconds) for each of the experiment combinations
  described in Part 2B.

* Provide the asymptotic complexity of your simulator under 4 scenarios:
    * The worst-case complexity when using the Array-Based Dictionary
    * The average-case complexity when using the Array-Based Dictionary
    * The worst-case complexity when using Open Hashing
    * The average-case complexity when using Open Hashing
* Summarize the results of your experiments,
  and explain the trends you see by referring to your asymptotic analyses.

### Notes

* Important reminder: do **not** `cout` actions for each order when doing these experiments.
  (`cout` is very slow.)
  Similarly, do not report the time spent reading the data from the file.
* Your analysis of the simulator will depend on the analyses of the data structures involved.
    * Look at the code to confirm the worst-case complexities.
    * Refer to the concepts from lecture for the average-case complexities.
* You should see a dramatic difference between the two Dictionary implementations.
  If you do not, something is probably wrong with your code.
* Again, use an open hash table with `2 * M` slots for an experiment with $M$ orders.


## Part 4: Documentation

This homework is a little more open-ended:
you have had to write your own `main` function.
Provide some documentation on how I (or anyone else who did not write your program)
can run your code
to reproduce the experimental results you reported in Part 3.

Write your documentation in the provided section at the top of this README file.
Use some markdown formatting! Things like headings, bulleted lists, code blocks...
[Here](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax)
is a guide, for your reference.

Your documentation must include:
* How to run your program
    - what options are available and how to specify them
    - how to reproduce the results you reported in Part 4
* Some sample output so the user can be confident it's running correctly

### Notes

* If you edit this README.md in VS Code, you can preview how it will render:
  right-click on the tab in the editor where it says "README.md"
  and select "Open Preview"
* Or, you can edit the README.md directly in github (make sure to `git pull` aftewards)


## Grading Criteria

### Earning *Completed*

* Implement the features from the first three parts of this homework, as described.
    * This includes writing unit tests.
    * I must be able to compile and run your code, including the tests.
* Answer the questions in Part 3 without substantial errors.
* You've written documentation for Part 4 as specified.
* I can read your code without finding obvious memory errors or other major issues.
* You've written helpful comments in your code to explain the ideas behind it.

### Earning *Distinguished*

The *Distinguished* category will be subjectively awarded to submissions where either:

The code is written *really* well, meaning things such as
* Your comments anticipate and explain any questions someone might have about your code.
* You've broken down the program into individual functions in a very well-organized way.
* I cannot find any problems in your code.

and/or you've done extra work.
(Make sure you've done everything needed for "Completed" first, though.)
Suggestions:
* Set up the project to use incremental compilation and a `Makefile`.
* Implement the `[]` operator for the Dictionaries,
  similar to how `std::map` allows it,
  and use it in your simulator.
* Implement an Array-Based Dictionary
  that keeps the Records sorted and uses Binary Search for lookup.
  Include it in your results.
  (Does it experimentally match your expectations?)
* Got an idea of your own? Ask me about it!
