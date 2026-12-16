#pragma once

#include "Menu.h"

#include "HasPayload.h"

#include "InternshipTerminationDetailsPayload.h"

#include "InternshipApplicationData.h"
#include "InternshipTerminationData.h"

class InternshipTerminationDetailsMenu : public Menu, public HasPayload<InternshipTerminationDetailsPayload>
{
public:
	InternshipTerminationDetailsMenu() : Menu(25) {}

public:
	void OnInit() override;
	void OnShowTitle() override;
	void OnShowContent() override;

private:
	void SendTerminationToReview(bool ignoreWarnings = false);

private:
	void ApproveInternshipTermination();
	void ReturnInternshipTermination();

private:
	void RecursiveReturnInternshipTermination(const std::string &rejectionReason);

private:
	InternshipApplicationData applicationData;
	InternshipTerminationData terminationData;

private:
	bool succeedToGetApplication;
	bool succeedToGetTermination;
};