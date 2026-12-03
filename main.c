#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "course.h"
#include "student.h"

// Set Global Variables and Linked Lists
CourseListNode* courseHead = NULL;
StudentListNode* studentHead = NULL;

// Read Function
// 1. Opens the input file.
// 2. Processes "Course ..." lines: creates a new CourseListNode and inserts it 
//into the course linked list in alphabetical order (using strcmp() on course IDs).
// 3. Processes student lines: creates or finds a StudentListNode for the student,
//inserts it into the student linked list in ascending order by student ID.
// 4. Adds the current course ID to the student's course array in alphabetical order.

void readCourseInfoFrom(char* fileName) {
    //Open input file in read mode
    FILE* fp = fopen(fileName, "r");
    if (!fp) {
        //Throw error if file cannot be opened
        fprintf(stderr, "Cannot open file: %s\n", fileName);
        exit(EXIT_FAILURE);
    }
    //Set line buffer to 256 (arbitrary size)
    char line[256];
    //Initialize course and student linked lists
    CourseListNode* currentCourseNode = NULL;
    //While there are lines in the file
    while (fgets(line, sizeof(line), fp)) {
        //Remove trailing newline character (empty lines)
        if (strlen(line) <= 1)
            continue;
        //Check if line starts with "Course" using strncmp
        if (strncmp(line, "Course", 6) == 0) {
            //Process course line
            char keyword[10], courseID[50], courseName[100];
            int capacity;
            //Use scanf to extract course details and if 4 values are not found, throw error
            if (sscanf(line, "%s %s %s %d", keyword, courseID, courseName, &capacity) != 4) {
                fprintf(stderr, "Invalid course line: %s", line);
                continue;
            }
            //Create a new CourseListNode. Allocate memory for course ID and name, and set capacity and studentCount
            CourseListNode* newCourseNode = (CourseListNode*)malloc(sizeof(CourseListNode));
            //Use strdup to allocate memory for course ID and name
            newCourseNode->course.id = strdup(courseID);
            newCourseNode->course.name = strdup(courseName);
            //Set capacity and studentCount
            newCourseNode->course.capacity = capacity;
            newCourseNode->course.studentCount = 0;
            //Allocate memory for students array
            newCourseNode->course.students = (int*)malloc(sizeof(int) * capacity);
            //Initialize students array
            newCourseNode->next = NULL;
            
            //Sorted insertion of newCourseNode into the course linked list (Alphabetical order by course ID)
            // Check if the list is empty or if the new course ID is less than the head's course ID
            if (courseHead == NULL || strcmp(newCourseNode->course.id, courseHead->course.id) < 0) {
                // Insert at head
                newCourseNode->next = courseHead;
                // Move pointer to newCourseNode
                courseHead = newCourseNode;
            } else {
                //curr points to the last node in the list
                CourseListNode* curr = courseHead;
                // While the next node exists and the new course ID is greater than or equal to the next node's course ID
                while (curr->next && strcmp(newCourseNode->course.id, curr->next->course.id) >= 0) {
                    curr = curr->next;
                }
                // Insert the new course node in the correct position
                newCourseNode->next = curr->next;
                curr->next = newCourseNode;
            }
            // Set currentCourseNode to the new course node
            currentCourseNode = newCourseNode;
        } else {
            //If line does not start with "Course", it is a student line
            // Process student line
            int studentID;
            char studentName[100];
            //Again use sscanf to extract student details and if 2 values are not found, throw error
            if (sscanf(line, "%d %s", &studentID, studentName) != 2) {
                fprintf(stderr, "Invalid student line: %s", line);
                continue;
            }
            // if currentCourseNode is NULL, it means no course has been defined yet
            if (currentCourseNode) {
                // Check if the course is not full before adding the student
                if (currentCourseNode->course.studentCount < currentCourseNode->course.capacity) {
                    // Add the student ID to the course's students array
                    currentCourseNode->course.students[currentCourseNode->course.studentCount++] = studentID;
                } else {
                    // Course is full, do not add the student
                    fprintf(stderr, "Course %s is over capacity!\n", currentCourseNode->course.id);
                }
            } else {
                // If no course has been defined yet, we cannot add the student (happens if student line comes before course line)
                fprintf(stderr, "Student line encountered before any course: %s", line);
                continue;
            }
            
            // Create or find the student node in the student linked list (ascending order by student id)
            //found, prev, and curr are used to traverse the student linked list
            StudentListNode* found = NULL;
            StudentListNode* previous = NULL;
            StudentListNode* current = studentHead;
            //while curr is not NULL and the current student ID is less than the next node's student ID
            while (current != NULL && current->student.id < studentID) {
                // Move prev to curr and curr to the next node
                previous = current;
                current = current->next;
            }
            // Check if the current node is the one we are looking for
            if (current != NULL && current->student.id == studentID) {
                //set found to curr
                found = current;
            }
            // If found is NULL, it means the student node does not exist in the list
            if (found == NULL) {
                //create a new StudentListNode
                // Allocate memory for the new student node
                StudentListNode* newStudentNode = (StudentListNode*)malloc(sizeof(StudentListNode));
                // use strdup to allocate memory for student name
                newStudentNode->student.id = studentID;
                newStudentNode->student.name = strdup(studentName);
                // Initialize courseCount to 0 and allocate memory for courses array
                newStudentNode->student.courseCount = 0;
                newStudentNode->student.courses = (char**)malloc(sizeof(char*) * MAX_COURSES_PER_STUDENT);
                newStudentNode->next = NULL;
                
                // Sorted insertion of newStudentNode into the student linked list (ascending order by student ID)
                // Check if the list is empty or if the new student ID is less than the head's student ID
                if (previous == NULL) {  
                    // Insert at head
                    newStudentNode->next = studentHead;
                    studentHead = newStudentNode;
                } else {
                    // Insert after prev
                    newStudentNode->next = previous->next;
                    previous->next = newStudentNode;
                }
                // Set found to the new student node
                found = newStudentNode;
            }
            
            // If found is not NULL, it means the student node already exists in the list
            if (found->student.courseCount < MAX_COURSES_PER_STUDENT) {
                // Add the current course ID to the student's courses array
                int position = found->student.courseCount;
                // Allocate memory for the new course ID using strdup
                found->student.courses[position] = strdup(currentCourseNode->course.id);
                // Increment the course count
                found->student.courseCount++;
                // Sort the courses array in alphabetical order
                int j = position;
                // Move the new course ID to its correct position in the sorted array
                while (j > 0 && strcmp(found->student.courses[j - 1], found->student.courses[j]) > 0) {
                    // Swap the course IDs
                    char* tempStr = found->student.courses[j - 1];
                    // set found->student.courses[j - 1] to found->student.courses[j]
                    found->student.courses[j - 1] = found->student.courses[j];
                    // set found->student.courses[j] to tempStr
                    found->student.courses[j] = tempStr;
                    // decrement j
                    j--;
                }
                // otherwise if the student has exceeded the maximum course limit
            } else {
                fprintf(stderr, "Student %d has exceeded the maximum course limit!\n", studentID);
            }
        }
    }
    //close file
    fclose(fp);
}


// Write Function
// 1. Opens the output file for writing.
// 2. Traverses the student linked list (sorted in ascending order by student ID).
// 3. For each student, prints the student ID and name.
// 4. For each course ID in the student's course array, searches for the corresponding course in the course list (sorted alphabetically)
//    and prints the course name, course ID, and capacity.

void writeStudentInfoTo(char* fileName) {
    //Open output file in write mode
    FILE* fp = fopen(fileName, "w");
    if (!fp) {
        //Throw error if file cannot be opened
        fprintf(stderr, "Cannot open file for writing: %s\n", fileName);
        exit(EXIT_FAILURE);
    }
    //Set studenthead to the head of the student linked list
    StudentListNode* sNode = studentHead;
    //While sNode is not NULL, it means there are still students in the list
    while (sNode) {
        // Print student ID and name from sNode
        fprintf(fp, "%d %s\n", sNode->student.id, sNode->student.name);
        // Print course details for each course in the student's courses array using for loop
        for (int i = 0; i < sNode->student.courseCount; i++) {
            // Get the course ID from the student's courses array, using courseid pointer
            char* courseid = sNode->student.courses[i];
            // Search for the course in the course linked list
            CourseListNode* cNode = courseHead;
            // While cNode is not NULL, it means there are still courses in the list
            while (cNode) {
                //use strcmp to compare course IDs and if they match, print course details
                if (strcmp(cNode->course.id, courseid) == 0) {
                    // Print course details from cNode
                    fprintf(fp, "%s %s %d\n", 
                            //set course name, course ID, and capacity to cNode->course.name,
                            cNode->course.name, 
                            cNode->course.id, 
                            cNode->course.capacity);
                    break;
                }
                // Move to the next course node if no match
                cNode = cNode->next;
            }
        }
        // Move to the next student node
        sNode = sNode->next;
    }
    //close the file
    fclose(fp);
}

//Cleanup function
void cleanup() {
    // Free the course linked list 
    CourseListNode* cNode = courseHead;
    // While cNode is not NULL, it means there are still courses in the list
    while (cNode) {
        // Free the course linked list node
        CourseListNode* temp = cNode;
        
        // Free the strings for course ID and name
        free(cNode->course.id);
        free(cNode->course.name);
        
        // Free the array that holds student IDs for this course
        free(cNode->course.students);
        
        // Move to the next node, then free the current node itself
        cNode = cNode->next;
        free(temp);
    }
    
    // Free the student linked list
    StudentListNode* sNode = studentHead;
    // While sNode is not NULL, it means there are still students in the list
    while (sNode) {
        // Free the student linked list node
        StudentListNode* temp = sNode;
        
        // Free the string for the student's name
        free(sNode->student.name);
        
        // For each course the student takes, free the stored course ID
        for (int i = 0; i < sNode->student.courseCount; i++) {
            free(sNode->student.courses[i]);
        }
        
        // Free the array of course ID pointers itself
        free(sNode->student.courses);
        
        // Move to the next node, then free the current node itself
        sNode = sNode->next;
        free(temp);
    }
}

// Main function to test (From Assignment Sheet)
// Compile with gcc main.c and ./a.out course.txt student.txt
int main(int argc, char** argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input-course-file output-student-file\n", argv[0]);
        return 1;
    }
    readCourseInfoFrom(argv[1]);
    writeStudentInfoTo(argv[2]);
    cleanup();
    return 0;
}
