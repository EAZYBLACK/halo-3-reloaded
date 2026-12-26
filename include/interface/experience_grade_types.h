#ifndef INTERFACE_EXPERIENCE_GRADE_TYPES_H
#define INTERFACE_EXPERIENCE_GRADE_TYPES_H

enum e_experience_grade
{
    _experience_grade_one = 0,
    _experience_grade_two,
    _experience_grade_three,
    _experience_grade_four,
    k_experience_grade_count
};

// Where a rank's grade sits in the experience tables, which hold four grades for each rank.
#define EXPERIENCE_RANK_AND_GRADE(rank, grade) ((rank) * k_experience_grade_count + (grade))

#endif // INTERFACE_EXPERIENCE_GRADE_TYPES_H
