#include "global_context.h"


#include <iostream>

//TAG MANAGER 

tag_manager::tag_manager()
{
	for (auto c : ENGINE_TAGS)
	{
		std::string str(c);
		tags_.push_back(str);
	}
	std::cout << "added default tags" << '\n';
}

int tag_manager::add_tag(std::string tag)
{
	if (get_id_of_tag(tag) >= 0)
	{
		std::wcout << "tag " << tag.c_str() << " already exists" << '\n';
		return -1;
	}
	tags_.push_back(tag);
	return 0;
}

//returns -1 if tag doesent exist
int tag_manager::get_id_of_tag(const std::string& tag) const
{
	for (unsigned int i = 0; i < tags_.size(); i++)
	{
		if (tags_.at(i) == tag)
		{
			return i;
		}
	}

	return -1;
}

unsigned int logger::get_current_log_amount() const
{
	return log_array_.size();
}

std::vector<log_entry>* logger::get_log_entries()
{
	return &log_array_;
}

void logger::print_to_log(const log_type type, std::string log)
{
	if (log_array_.size() > max_logs)
	{
	}
	log_array_.emplace_back(log_entry(type, log));
}

void logger::print_info(std::string log)
{
	print_to_log(log_info, log);
}

void logger::print_warning(std::string log)
{
	print_to_log(log_warning, log);
}

void logger::print_error(std::string log)
{
	print_to_log(log_error, log);
}
