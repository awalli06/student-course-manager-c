# Student and Course Manager in C

A C file-processing application that builds linked student/course records and writes student enrollment information in sorted order.

## Features

- Course and student record parsing
- Linked-list storage
- Sorted course and student insertion
- Enrollment tracking
- Dynamic-memory cleanup

## Run locally

```sh
make
./course-manager examples/courses.txt students-output.txt
```

The example contains fictional students. The original course roster and generated outputs are excluded.

## Status and limitations

Educational file-processing program with a strict input format. The packaging adds argument validation to avoid dereferencing missing command-line arguments; the original parsing implementation is otherwise retained.

## Credits

Developed by Alhan Walli as university coursework. Original source comments and any collaborator credits are retained.
