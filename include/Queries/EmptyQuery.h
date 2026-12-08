#pragma once

#include "IQuery.h"

namespace database
{
	class EmptyQuery final : public IQuery
	{
	public:
		EmptyQuery() = default;

		std::string_view getQuery() const override;

		~EmptyQuery() = default;
	};
}
