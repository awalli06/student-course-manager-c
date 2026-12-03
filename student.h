#ifndef STUDENT_H
#define STUDENT_H

//Max number of courses a student can enroll in
#define MAX_COURSES_PER_STUDENT 10

 //Structure representing a student.
 //Fields:
 //- id          : ID Integer.
 //- name        : A string containing the student's name.
 //- courses     : A pointer to a array of strings. Each string is a course ID
 //                showing a course the student is enrolled in.
 // - courseCount : The number of courses that the student is currently enrolled in.

typedef struct {
    int id;
    char* name;
    char** courses;
    int courseCount;
} Student;

 //Structure for a node in the linked list of students.
 //Each node contains:
 //- student : A Student structure containing all the student data.
 //- next    : A pointer to the next node in the student linked list.

typedef struct StudentListNode {
    Student student;
    struct StudentListNode* next;
} StudentListNode;

#endif
