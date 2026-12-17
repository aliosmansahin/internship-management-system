#pragma once

#include "Menu.h"

#include "HasPayload.h"

#include "InternshipApplicationData.h"
#include "InternshipTerminationData.h"

#include "InternshipReviewPayload.h"

#include "Helper/Field/EditableField.h"

class ReviewInternshipMenu : public virtual Menu, public HasPayload<InternshipReviewPayload>
{
public:
    ReviewInternshipMenu() : Menu(25) {}

public:
    void OnInit() override;
    void OnShowTitle() override;
    void OnShowContent() override;

private:
    void ReviewInternship();
    void SendReview();

private:
    void InitFields();
    void GetInputs();
    void EditInputs();
    void PrintInputs();
    void ConfirmInputs();

private:
    double GetScoreFromUser(const std::string &label);

private:
    InternshipApplicationData applicationData;
    InternshipTerminationData terminationData;

private:
    bool succeedToGetApplication;
    bool succeedToGetTermination;

private:
    std::vector<EditableField> fields;

private:
    double projectScore;
    double designScore;
    double presentationScore;
    double contentScore;
    double interviewScore;
};
