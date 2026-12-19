#pragma once

/*
    Added ENDING_APPROVED state for applications.

    WHY:
        Internship termination approval must differ from the reviewing logic.
        Thats because the reviewing logic must require the review data,
        which is not have to be ready for approval time.
*/
enum class InternshipApplicationStatus
{
    APPLICATION_PENDING,
    APPLICATION_RETURNED,
    APPLICATION_APPROVED,
    ENDING_PENDING,
    ENDING_RETURNED,
    ENDING_APPROVED, // Added for stating the application waits for a review, see above of this enum class
    REVIEWED
};
