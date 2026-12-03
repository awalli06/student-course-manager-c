#ifndef COURSE_H
#define COURSE_H

 //Structure representing a course.
 //Fields:
 //id           : A string of id (1xc3)
 //name         : A string containing the course name (e.g., "IntroToProgramming").
 //capacity     : An integer value representing the maximum number of students allowed in the course.
 //students     : A pointer to a array of integers. Each integer is a student ID
 //               that indicates which students are enrolled in the course.
 //studentCount : The current number of students enrolled in the course.

typedef struct {
    char* id;
    char* name;
    int capacity;
    int* students;
    int studentCount;
} Course;

 //Structure for a node in the linked list of courses.
 //Each node contains:
 //course : A Course structure containing all course data.
 //next   : A pointer to the next node in the course linked list.

typedef struct CourseListNode {
    Course course;
    struct CourseListNode* next;
} CourseListNode;

#endif
