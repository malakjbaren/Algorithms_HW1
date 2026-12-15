
#include "Algorithms.h"
#include <algorithm>
#include <limits>

// Compare courses according to the required order.
static bool comesBefore(const Course& a,
                        const Course& b,
                        bool byStart) {
    if (byStart) {
        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;
    } else {
        if (a.finish != b.finish)
            return a.finish < b.finish;

        if (a.start != b.start)
            return a.start < b.start;
    }

    return a.id < b.id;
}

// Merge two sorted parts.
static void merge(std::vector<Course>& courses,
                  std::size_t left,
                  std::size_t mid,
                  std::size_t right,
                  bool byStart) {

    std::vector<Course> temp;

    std::size_t i = left;
    std::size_t j = mid;

    while (i < mid && j < right) {
        if (!comesBefore(courses[j], courses[i], byStart))
            temp.push_back(courses[i++]);
        else
            temp.push_back(courses[j++]);
    }

    while (i < mid)
        temp.push_back(courses[i++]);

    while (j < right)
        temp.push_back(courses[j++]);

    for (std::size_t k = 0; k < temp.size(); ++k)
        courses[left + k] = temp[k];
}

// Recursive merge sort.
static void mergeSortHelper(std::vector<Course>& courses,
                            std::size_t left,
                            std::size_t right,
                            bool byStart) {

    if (right - left <= 1)
        return;

    std::size_t mid = left + (right - left) / 2;

    mergeSortHelper(courses, left, mid, byStart);
    mergeSortHelper(courses, mid, right, byStart);

    merge(courses, left, mid, right, byStart);
}

// Sort courses by finish time.
void mergeSort(std::vector<Course>& courses) {
    mergeSortHelper(courses, 0, courses.size(), false);
}



// Select the maximum number of non-overlapping courses.
std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses) {

    std::vector<Course> selected;

    int lastFinish = std::numeric_limits<int>::min();

    for (const Course& course : sortedCourses) {
        if (course.start >= lastFinish) {
            selected.push_back(course);
            lastFinish = course.finish;
        }
    }

    return selected;
}


// Allocate all courses using the minimum number of classrooms.
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {

    std::vector<Course> sorted = courses;

    // Sort by start time.
    mergeSortHelper(sorted, 0, sorted.size(), true);

    std::vector<std::vector<Course>> rooms;
    std::vector<int> roomFinish;

    for (const Course& course : sorted) {

        std::size_t bestRoom = rooms.size();

        // Find the available room with the earliest finish time.
        for (std::size_t i = 0; i < rooms.size(); ++i) {

            if (roomFinish[i] <= course.start) {

                if (bestRoom == rooms.size() ||
                    roomFinish[i] < roomFinish[bestRoom]) {

                    bestRoom = i;
                }
            }
        }

        // Open a new room if no existing room is available.
        if (bestRoom == rooms.size()) {

            rooms.push_back(std::vector<Course>{course});
            roomFinish.push_back(course.finish);

        } else {

            rooms[bestRoom].push_back(course);
            roomFinish[bestRoom] = course.finish;
        }
    }

    return rooms;
}


// Maximize total enrollments using dynamic programming.
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses) {

    std::size_t n = sortedCourses.size();

    std::vector<std::size_t> p(n, 0);
    std::vector<long long> dp(n + 1, 0);

    // Find the previous compatible course.
    for (std::size_t j = 0; j < n; ++j) {
        for (std::size_t i = j; i > 0; --i) {
            if (sortedCourses[i - 1].finish <=
                sortedCourses[j].start) {

                p[j] = i;
                break;
            }
        }
    }

    // Fill the dynamic programming table.
    for (std::size_t j = 1; j <= n; ++j) {

        long long include =
            sortedCourses[j - 1].enrollments +
            dp[p[j - 1]];

        long long exclude = dp[j - 1];

        dp[j] = std::max(include, exclude);
    }

    // Reconstruct the selected courses.
    std::vector<Course> selected;

    std::size_t j = n;

    while (j > 0) {

        long long include =
            sortedCourses[j - 1].enrollments +
            dp[p[j - 1]];

        long long exclude = dp[j - 1];

        if (include > exclude) {
            selected.push_back(sortedCourses[j - 1]);
            j = p[j - 1];
        } else {
            --j;
        }
    }

    std::reverse(selected.begin(), selected.end());

    return selected;
}

// Check whether two courses overlap.
static bool overlaps(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}

// Check whether a subset contains overlapping courses.
static bool validSubset(
    const std::vector<Course>& courses,
    std::size_t mask) {

    for (std::size_t i = 0; i < courses.size(); ++i) {
        if (!(mask & (std::size_t(1) << i)))
            continue;

        for (std::size_t j = i + 1; j < courses.size(); ++j) {
            if ((mask & (std::size_t(1) << j)) &&
                overlaps(courses[i], courses[j])) {

                return false;
            }
        }
    }

    return true;
}

// Exhaustive solution for COUNT.
std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses) {

    std::size_t best = 0;
    std::size_t total = std::size_t(1) << courses.size();

    for (std::size_t mask = 0; mask < total; ++mask) {

        if (!validSubset(courses, mask))
            continue;

        std::size_t count = 0;

        for (std::size_t i = 0; i < courses.size(); ++i) {
            if (mask & (std::size_t(1) << i))
                ++count;
        }

        best = std::max(best, count);
    }

    return best;
}

// Exhaustive solution for ENROLLMENTS.
long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses) {

    long long best = 0;
    std::size_t total = std::size_t(1) << courses.size();

    for (std::size_t mask = 0; mask < total; ++mask) {

        if (!validSubset(courses, mask))
            continue;

        long long sum = 0;

        for (std::size_t i = 0; i < courses.size(); ++i) {
            if (mask & (std::size_t(1) << i))
                sum += courses[i].enrollments;
        }

        best = std::max(best, sum);
    }

    return best;
}

// Recursively examine possible classroom partitions.
static void searchRooms(
    const std::vector<Course>& courses,
    std::size_t index,
    std::vector<std::vector<Course>>& rooms,
    std::size_t& best) {

    if (index == courses.size()) {
        best = std::min(best, rooms.size());
        return;
    }

    const Course& current = courses[index];

    // Try every compatible existing room.
    for (std::size_t r = 0; r < rooms.size(); ++r) {

        bool compatible = true;

        for (const Course& other : rooms[r]) {
            if (overlaps(current, other)) {
                compatible = false;
                break;
            }
        }

        if (compatible) {
            rooms[r].push_back(current);

            searchRooms(courses, index + 1, rooms, best);

            rooms[r].pop_back();
        }
    }

    // Try opening a new room.
    rooms.push_back(std::vector<Course>{current});

    searchRooms(courses, index + 1, rooms, best);

    rooms.pop_back();
}

// Exhaustive solution for ROOMS.
std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses) {

    std::vector<std::vector<Course>> rooms;
    std::size_t best = courses.size();

    searchRooms(courses, 0, rooms, best);

    return best;
}
