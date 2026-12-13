#pragma once
#include <cstdint>

#include "Label.h"
#include "Link.h"
#include "Stage.h"
#include "Status.h"
#include "Format.h"
#include "TestCase.h"


namespace allure { namespace model {

	class TestSuite
	{
	public:
		TestSuite();
		TestSuite(const TestSuite&);
		virtual ~TestSuite() = default;

		std::string getUUID() const;
		std::string getName() const;
		std::string getDescription() const;
		std::string getTmsId() const;
		std::string getHistoryId() const;
		std::string getTestCaseId() const;
		std::string getFullName() const;
		Status getStatus() const;
		Stage getStage() const;
		std::int64_t getStart() const;
		std::int64_t getStop() const;
		Format getFormat() const;

		void setUUID(const std::string&);
		void setName(const std::string&);
		void setDescription(const std::string&);
		void setTmsId(const std::string&);
		void setHistoryId(const std::string&);
		void setTestCaseId(const std::string&);
		void setFullName(const std::string&);
		void setStatus(Status);
		void setStage(Stage);
		void setStart(std::int64_t);
		void setStop(std::int64_t);
		void setFormat(Format);

		const std::vector<Label>& getLabels() const;
		const Label* getLabel(const std::string& name) const;
		void addLabel(const Label&);

		const std::vector<Link>& getLinks() const;
		void addLink(const Link&);

		std::vector<TestCase>& getTestCases();
		const std::vector<TestCase>& getTestCases() const;
		void addTestCase(const TestCase&);
		void clearTestCases();

		virtual TestSuite& operator= (const TestSuite&);
		friend bool operator== (const TestSuite& lhs, const TestSuite& rhs);
		friend bool operator!= (const TestSuite& lhs, const TestSuite& rhs);

	private:
		std::string m_uuid;
		std::string m_name;
		std::string m_description;
		std::string m_tmsId;
		std::string m_historyId;
		std::string m_testCaseId;
		std::string m_fullName;
		Status m_status;
		Stage m_stage;
		std::int64_t m_start;
		std::int64_t m_stop;
		Format m_format;

		std::vector<Label> m_labels;
		std::vector<Link> m_links;
		std::vector<TestCase> m_testCases;
	};

}} // namespace allure::model
