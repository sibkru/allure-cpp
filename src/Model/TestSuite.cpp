#include "TestSuite.h"


namespace allure { namespace model {

	TestSuite::TestSuite()
		:m_uuid()
		,m_name()
		,m_description("")
		,m_tmsId("")
		,m_historyId("")
		,m_testCaseId("")
		,m_fullName("")
		,m_status(Status::UNKNOWN)
		,m_stage(Stage::PENDING)
		,m_start(0)
		,m_stop(0)
		,m_format(Format::DEFAULT)
		,m_labels()
		,m_links()
		,m_testCases()
	{
	}

	TestSuite::TestSuite(const TestSuite& other)
		:m_uuid(other.m_uuid)
		,m_name(other.m_name)
		,m_description(other.m_description)
		,m_tmsId(other.m_tmsId)
		,m_historyId(other.m_historyId)
		,m_testCaseId(other.m_testCaseId)
		,m_fullName(other.m_fullName)
		,m_status(other.m_status)
		,m_stage(other.m_stage)
		,m_start(other.m_start)
		,m_stop(other.m_stop)
		,m_format(other.m_format)
		,m_labels(other.m_labels)
		,m_links(other.m_links)
		,m_testCases(other.m_testCases)
	{
	}

	std::string TestSuite::getUUID() const
	{
		return m_uuid;
	}

	std::string TestSuite::getName() const
	{
		return m_name;
	}

	std::string TestSuite::getDescription() const
	{
		return m_description;
	}

	std::string TestSuite::getTmsId() const
	{
		return m_tmsId;
	}

	std::string TestSuite::getHistoryId() const
	{
		return m_historyId;
	}

	std::string TestSuite::getTestCaseId() const
	{
		return m_testCaseId;
	}

	std::string TestSuite::getFullName() const
	{
		return m_fullName;
	}

	Status TestSuite::getStatus() const
	{
		return m_status;
	}

	Stage TestSuite::getStage() const
	{
		return m_stage;
	}

	std::int64_t TestSuite::getStart() const
	{
		return m_start;
	}

	std::int64_t TestSuite::getStop() const
	{
		return m_stop;
	}

	Format TestSuite::getFormat() const
	{
		return m_format;
	}

	void TestSuite::setUUID(const std::string& uuid)
	{
		m_uuid = uuid;
	}

	void TestSuite::setName(const std::string& name)
	{
		m_name = name;
	}

	void TestSuite::setDescription(const std::string& description)
	{
		m_description = description;
	}

	void TestSuite::setTmsId(const std::string& tmsId)
	{
		m_tmsId = tmsId;
	}

	void TestSuite::setHistoryId(const std::string& historyId)
	{
		m_historyId = historyId;
	}

	void TestSuite::setTestCaseId(const std::string& testCaseId)
	{
		m_testCaseId = testCaseId;
	}

	void TestSuite::setFullName(const std::string& fullName)
	{
		m_fullName = fullName;
	}

	void TestSuite::setStatus(Status status)
	{
		m_status = status;
	}

	void TestSuite::setStage(Stage stage)
	{
		m_stage = stage;
	}

	void TestSuite::setStart(std::int64_t start)
	{
		m_start = start;
	}

	void TestSuite::setStop(std::int64_t stop)
	{
		m_stop = stop;
	}

	void TestSuite::setFormat(Format format)
	{
		m_format = format;
	}

	const std::vector<Label>& TestSuite::getLabels() const
	{
		return m_labels;
	}

	const Label* TestSuite::getLabel(const std::string& name) const
	{
		for (auto& label : m_labels)
		{
			if (label.getName() == name)
			{
				return &label;
			}
		}

		return nullptr;
	}

	void TestSuite::addLabel(const Label& newLabel)
	{
		const std::string& name = newLabel.getName();
		if (Label::isSingletonName(name))
		{
			auto existingLabel = const_cast<Label*>(getLabel(name));
			if (existingLabel)
			{
				*existingLabel = newLabel;
				return;
			}
		}
		else
		{
			for (const auto& existing : m_labels)
			{
				if (existing.getName() == name && existing.getValue() == newLabel.getValue())
				{
					return;
				}
			}
		}

		m_labels.push_back(newLabel);
	}

	const std::vector<Link>& TestSuite::getLinks() const
	{
		return m_links;
	}

	void TestSuite::addLink(const Link& link)
	{
		m_links.push_back(link);
	}

	std::vector<TestCase>& TestSuite::getTestCases()
	{
		return m_testCases;
	}

	const std::vector<TestCase>& TestSuite::getTestCases() const
	{
		return m_testCases;
	}

	void TestSuite::addTestCase(const TestCase& testCase)
	{
		m_testCases.push_back(testCase);
	}

	void TestSuite::clearTestCases()
	{
		m_testCases.clear();
	}

	TestSuite& TestSuite::operator= (const TestSuite& other)
	{
		m_uuid = other.m_uuid;
		m_name = other.m_name;
		m_description = other.m_description;
		m_tmsId = other.m_tmsId;
		m_historyId = other.m_historyId;
		m_testCaseId = other.m_testCaseId;
		m_fullName = other.m_fullName;
		m_status = other.m_status;
		m_stage = other.m_stage;
		m_start = other.m_start;
		m_stop = other.m_stop;

		m_labels = other.m_labels;
		m_links = other.m_links;
		m_testCases = other.m_testCases;

		return *this;
	}

	bool operator== (const TestSuite& lhs, const TestSuite& rhs)
	{
		return (lhs.m_uuid == rhs.m_uuid) &&
			   (lhs.m_name == rhs.m_name) &&
			   (lhs.m_description == rhs.m_description) &&
			   (lhs.m_tmsId == rhs.m_tmsId) &&
			   (lhs.m_historyId == rhs.m_historyId) &&
			   (lhs.m_testCaseId == rhs.m_testCaseId) &&
			   (lhs.m_fullName == rhs.m_fullName) &&
			   (lhs.m_status == rhs.m_status) &&
			   (lhs.m_stage == rhs.m_stage) &&
			   (lhs.m_start == rhs.m_start) &&
			   (lhs.m_stop == rhs.m_stop) &&
			   (lhs.m_labels == rhs.m_labels) &&
			   (lhs.m_links == rhs.m_links) &&
			   (lhs.m_testCases == rhs.m_testCases);
	}

	bool operator!= (const TestSuite& lhs, const TestSuite& rhs)
	{
		return !(lhs == rhs);
	}

}} // namespace allure::model
