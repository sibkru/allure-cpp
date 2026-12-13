#pragma once

#include <string>


namespace allure { namespace model {

	class Label
	{
	public:
		Label();
		Label(const Label&);
		virtual ~Label() = default;

		std::string getName() const;
		std::string getValue() const;

		void setName(const std::string&);
		void setValue(const std::string&);

		static bool isSingletonName(const std::string& name);

		virtual Label& operator= (const Label&);
		friend bool operator== (const Label& lhs, const Label& rhs);
		friend bool operator!= (const Label& lhs, const Label& rhs);

	private:
		std::string m_name;
		std::string m_value;
	};

}} // namespace allure::model
