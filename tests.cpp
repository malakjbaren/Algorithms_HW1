
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

// Calculate total enrollments.
static long long sumEnrollments(
    const std::vector<Course>& courses) {

    long long sum = 0;

    for (const Course& c : courses)
        sum += c.enrollments;

    return sum;
}

// Check that courses do not overlap.
static bool noOverlap(const std::vector<Course>& courses) {

    for (std::size_t i = 0; i < courses.size(); ++i) {
        for (std::size_t j = i + 1; j < courses.size(); ++j) {
            if (courses[i].start < courses[j].finish &&
                courses[j].start < courses[i].finish)
                return false;
        }
    }

    return true;
}

TEST_CASE("Merge Sort") {

    std::vector<Course> courses = {
        {"A", 10, 30, 5},
        {"B", 0, 10, 8},
        {"C", 10, 20, 4}
    };

    mergeSort(courses);

    CHECK(courses[0].id == "B");
    CHECK(courses[1].id == "C");
    CHECK(courses[2].id == "A");
}

TEST_CASE("COUNT") {

    std::vector<Course> courses = {
        {"A", 540, 600, 4},
        {"B", 600, 660, 4},
        {"C", 540, 660, 11}
    };

    mergeSort(courses);

    auto result = selectCourses(courses);

    CHECK(result.size() == 2);
    CHECK(noOverlap(result));
    CHECK(result.size() ==
          optimalCountExhaustive(courses));
}

TEST_CASE("ROOMS") {

    std::vector<Course> courses = {
        {"A", 540, 600, 4},
        {"B", 600, 660, 4},
        {"C", 540, 660, 11}
    };

    auto rooms = allocateClassrooms(courses);

    CHECK(rooms.size() == 2);
    CHECK(rooms.size() ==
          minClassroomsExhaustive(courses));

    std::size_t total = 0;

    for (const auto& room : rooms) {
        CHECK(noOverlap(room));
        total += room.size();
    }

    CHECK(total == courses.size());
}

TEST_CASE("ENROLLMENTS") {

    std::vector<Course> courses = {
        {"A", 540, 600, 4},
        {"B", 600, 660, 4},
        {"C", 540, 660, 11}
    };

    mergeSort(courses);

    auto result = selectCoursesDP(courses);

    CHECK(sumEnrollments(result) == 11);
    CHECK(noOverlap(result));
    CHECK(sumEnrollments(result) ==
          optimalEnrollmentsExhaustive(courses));
}

TEST_CASE("Empty input") {

    std::vector<Course> courses;

    mergeSort(courses);

    CHECK(selectCourses(courses).empty());
    CHECK(allocateClassrooms(courses).empty());
    CHECK(selectCoursesDP(courses).empty());

    CHECK(optimalCountExhaustive(courses) == 0);
    CHECK(minClassroomsExhaustive(courses) == 0);
    CHECK(optimalEnrollmentsExhaustive(courses) == 0);
}

TEST_CASE("Tie breaking") {

    std::vector<Course> courses = {
        {"B", 0, 10, 5},
        {"A", 0, 10, 5}
    };

    mergeSort(courses);

    REQUIRE(courses[0].id == "A");

    auto result = selectCoursesDP(courses);

    REQUIRE(result.size() == 1);
    CHECK(result[0].id == "A");
}

TEST_CASE("Compare with exhaustive solutions") {

    std::vector<Course> courses = {
        {"A", 0, 10, 3},
        {"B", 5, 15, 8},
        {"C", 10, 20, 5},
        {"D", 15, 25, 7},
        {"E", 20, 30, 9}
    };

    for (std::size_t mask = 0; mask < 32; ++mask) {

        std::vector<Course> sample;

        for (std::size_t i = 0; i < 5; ++i) {
            if (mask & (std::size_t(1) << i))
                sample.push_back(courses[i]);
        }

        mergeSort(sample);

        auto count = selectCourses(sample);
        auto rooms = allocateClassrooms(sample);
        auto dp = selectCoursesDP(sample);

        CHECK(count.size() ==
              optimalCountExhaustive(sample));

        CHECK(rooms.size() ==
              minClassroomsExhaustive(sample));

        CHECK(sumEnrollments(dp) ==
              optimalEnrollmentsExhaustive(sample));

        CHECK(noOverlap(count));
        CHECK(noOverlap(dp));

        std::size_t total = 0;

        for (const auto& room : rooms) {
            CHECK(noOverlap(room));
            total += room.size();
        }

        CHECK(total == sample.size());
    }
}
