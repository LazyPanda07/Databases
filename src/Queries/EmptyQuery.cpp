#include "Queries/EmptyQuery.h"

namespace database
{
	std::string_view EmptyQuery::getQuery() const
	{
		static constexpr std::string_view query;

		return query;
	}
}
