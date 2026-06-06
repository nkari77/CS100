[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=15530675)

# A Song Recommender
 > **Author list**
 
 > Zhenwei Yang: https://github.com/zyang-r
 
 > Nate Kariuki: https://github.com/nkari77

 > Ilhaan Abdullah: https://github.com/ilhaan-15

 > Justin Song: https://github.com/jsong138

 ## Project Features
 > This project is a song recommendation application, each song was organized into different categories based on specific attributes. User can create a song list, the recommendation algorithms would recommend songs that mostly close to the user's taste based on user's songlist.
 
 >**Song Attributes** 

Each song would have five attributes. 
 1. **Artist** (Ex: Michael Jackson)
 2. **Album** (Ex: Thriller)
 3. **Primary genre** (Ex: Pop)
 4. **Secondary genre** (Ex: Funk)
 5. **Time** (Ex: 1980s)

>**Song List Management:** 
* Users can create and manage a **personalized song list**.
* The application will provide functions to **add** and **remove** songs from this list.

>**Recommendation Algorithms:**
* **General Recommendations:** This algorithm will analyze the existing songs in the user's list, organizing them based on their attributes, find similarities between user's songs. Recommend songs that closely match the user's general taste.
* **Specific Recommendations:** Additional algorithms(five other algorithms) will be implemented to recommend songs based on particular attributes such as artist, album, primary genre, secondary genre, or time.

>**Recommendation Output:**
* Users can choose to receive a **single** recommended song or a list of up to **10 songs** based on their preferences.

>**Why this is interesting?** 
*  A Song recommender program seems interesting for us to create,
and it also has a wide range of real-life application scenarios. Many music app has this kind of mechnism on recommending songs based on user's taste. 

 ## Language/Tools/Technologies

 > * `C/C++`
 > * `CMake`
 > * `Valgrind`
 > * `Git/Github`
 > * `GoogleTest`
 
 > (This list may change over the course of the project)

 ## Input/Output
  > **Input:** `Song names`, `artist`, `album`, `genre`, `time`.

  > **Output:** A single or unsorted list of recommended songs based on input.


## Phase II
 > Four user stories created, which would be what we'll working on.

## User Interface Specification
> Basically, this is the main menu, user can choose by entering the command.
> ![exit](https://github.com/user-attachments/assets/81f950b9-efcc-4caa-8ebf-7ff8fbb012f5)

> If user choose recommend, there would be more option for recommendation.
> ![rec 1](https://github.com/user-attachments/assets/3b948a67-8173-483c-991b-2261eaac1b06)

> If user choose general recommend, it would ask if user want to show it in single or in ten.

> ![rec 2](https://github.com/user-attachments/assets/f1deec28-0f53-4dc0-b79b-56164299b94b)

> If user choose specific recommend, it would show this sub-menu.

### Navigation Diagram
> ![Sitemap planning](https://github.com/user-attachments/assets/32c20f25-6eea-46dc-b9c7-c346ce649110)

## Class Diagram
 > ![UML class](https://github.com/user-attachments/assets/b05595dc-4862-45f4-9a82-424444bba925)

 > This class diagram basically showed all the features needed for the project.

## Kanban board

**This is an archive for our project's Kanban board if TA couldn't access it in the repo.**

![FInal kanban](https://github.com/user-attachments/assets/2cd06a70-597b-4bfe-b465-71120e92a6d2)


 > ## Phase III
**A quick relection on appying SOLID principles to my class diagram.**

The class diagram we've got reflects a clear application of the SOLID principles, particularly Single Responsibility Principle (SRP) and Open/Closed Principle (OCP).

Single Responsibility Principle (SRP): Each class in the diagram, such as song, songList, and various recommendation types, has a well-defined responsibility, focusing on specific tasks like managing songs or providing recommendations. This separation of concerns ensures that changes in one area (e.g., song management) do not impact unrelated functionalities).

Open/Closed Principle (OCP): The recommendation algorithms are designed to be open for extension but closed for modification. By separating the general and specific recommendation logic into distinct classes, you can extend the system with new recommendation strategies without modifying the existing code. This is facilitated by using abstraction in your design, which allows new types of recommendations to be added with minimal changes to existing classes.

These principles contribute to writing better code by enhancing modularity, making it easier to maintain, extend, and test. The structured design ensures that any future changes or additions can be made independently, minimizing the risk of introducing bugs in other parts of the system.
 
 > ## Final deliverable
This is the final delivery for our project.

 ## Screenshots
> * Basic input options for user's song list.
![Input 1](https://github.com/user-attachments/assets/554110ed-48f9-4ffe-b262-5338bcef2dde)

> * Output(print) the whole user's song list.
![input and output](https://github.com/user-attachments/assets/8aa725cb-c2f8-4572-b60f-8eb5c4d4a221)

> * A basic show for general recommendation.
![general](https://github.com/user-attachments/assets/a4de6179-5e63-44eb-a404-bc56d29806d7)

> * A show to the specific recommendations and save, exit mechanism.
![specific](https://github.com/user-attachments/assets/3485f2d8-91b3-4d76-8d66-3921c260081e)

 ## Installation/Usage
 1. To use this program, actions in this instruction are required.
 2. Clone this repository into any IDE that user prefer, recursively. The googletest folder is already in the repo., so no need to add it.
 3. However, cmake tools should be available for the user's IDE, in order to avoid any errors.
 4. In order to run the program, make sure the terminal is in the main directory of the program.
 5. Simply put `cd build', then input command `cmake ..`, compile by putting `make`. (Or just click the little gear icon for build if user is using VScode.
 6. Put `cd ..` to return to the main directory so the mechnism of multiple users can work.
 7. Put `./build/SongList` To run the program, user now could interact with the program in the terminal now. (Or push the little triangle icon to start the program if user is using VScode.)
 8. If user want to test the program, put `./build/test`.
 9. The program would always return to the main menu, user can put `exit` to shut the program down when they're in main menu.
 ## Testing
 > For this project, we created multiple unit tests to make sure all the core functions of this program can be use and no errors. All the five tests here are meant to be pass if the program has completed functions. Put `./build/test` to run test.
 ![tests](https://github.com/user-attachments/assets/eca63058-8824-448d-bea6-4f9d76ee18e6)
