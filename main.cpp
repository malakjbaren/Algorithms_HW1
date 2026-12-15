
#include <iostream>
#include <vector>
#include "Algorithms.h"

// Calculate total enrollments.
static long long totalEnrollments(
    const std::vector<Course>& courses) {

    long long total = 0;

    for (const Course& course : courses)
        total += course.enrollments;

    return total;
}

// Print course information.
static void printCourse(const Course& course) {
    std::cout << course.id << " "
              << course.start << " "
              << course.finish << " "
              << course.enrollments << "\n";
}

int main() {

    std::size_t n;
    std::cin >> n;

    std::vector<Course> courses(n);

    // Read input.
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> courses[i].id
                 >> courses[i].start
                 >> courses[i].finish
                 >> courses[i].enrollments;
    }

    // Sort a copy by finish time.
    std::vector<Course> sorted = courses;
    mergeSort(sorted);

    // Run the three algorithms.
    std::vector<Course> countResult =
        selectCourses(sorted);

    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    std::vector<Course> enrollmentResult =
        selectCoursesDP(sorted);

    // Print COUNT.
    std::cout << "COUNT\n";

    std::cout << countResult.size() << " "
              << totalEnrollments(countResult) << "\n";

    for (const Course& course : countResult)
        printCourse(course);

    // Print ROOMS.
    std::cout << "ROOMS\n";
    std::cout << rooms.size() << "\n";

    for (std::size_t i = 0; i < rooms.size(); ++i) {
        for (const Course& course : rooms[i]) {
            std::cout << i + 1 << " ";
            printCourse(course);
        }
    }

    // Print ENROLLMENTS.
    std::cout << "ENROLLMENTS\n";

    std::cout << enrollmentResult.size() << " "
              << totalEnrollments(enrollmentResult) << "\n";

    for (const Course& course : enrollmentResult)
        printCourse(course);

    return 0;
}
