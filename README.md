# CS-300-Module-8-Journal

Data Structures and Algorithms - Reflection


What was the problem you were solving in the projects for this course?

In these projects, I designed and analyzed software to help academic advisors at ABC University access and manage computer science course information. The goal was to create a program that could read course data from a file, store each course efficiently in a suitable data structure, and then output a clean, alphanumeric list of all courses. Project One focused on understanding the performance trade-offs between different data structures, while Project Two focused on implementing a working program using a Binary Search Tree (BST) to organize and retrieve course information efficiently.

How did you approach the problem?

I started by analyzing how data structures affect both runtime and memory. I compared arrays, vectors, hash tables, and trees to determine which structure best balanced performance and scalability. Because the data involved frequent lookups and ordered traversal, I chose a BST for Project Two. I followed the pseudocode I created earlier in the course, which described how to open and validate the CSV file, parse each line into a course object, and insert each course into the tree. This structured approach helped me keep the design organized and ensured I could reason through the computational cost of every step.

How did you overcome any roadblocks you encountered while going through the activities or project?

One of the biggest challenges was debugging file input and data parsing errors. Early on, the program failed when course lines were missing prerequisites or had formatting inconsistencies. To fix this, I implemented validation logic that checked for at least two parameters per line and verified that every prerequisite course existed in the dataset. Another challenge was understanding how to implement and traverse the BST properly. Reviewing lecture materials, testing small examples, and using print statements for debugging helped me overcome these issues and confirm that the tree was storing and printing courses correctly.

How has your work on this project expanded your approach to designing software and developing programs?

These projects helped me realize that choosing the right data structure is central to writing efficient software. Instead of jumping straight into coding, I learned to plan around how the data will be accessed, modified, and stored. I now approach design problems by analyzing algorithmic complexity and considering how each design decision impacts runtime and memory usage. This course strengthened my ability to combine theoretical analysis with practical implementation.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

Throughout these projects, I developed a stronger appreciation for writing clean, well-documented, and modular code. I began using consistent variable names, descriptive comments, and separated logic into smaller functions to make the program easier to read and update. By organizing the program into clearly defined parts; file input, object creation, data storage, and course printing; I made it easier to extend in the future, such as by switching to a different data structure or adding new search options. This mindset will help me write maintainable and scalable code in future software development projects.
