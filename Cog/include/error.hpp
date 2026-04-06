#pragma once

#include "core.hpp"

namespace cg {

	class Position;

	class Err {
	public:

		// The error type
		enum class Type : u8 {
			IllegalCharErr,
			InvalidSyntaxErr,
			CompileErr,
			RuntimeErr,
		};

		Err() = default;
		Err(Position pos, Type type, str description);

		// convert Err to a string
		str ToString() const { return m_msg; }

		// convert Err::Type to a string
		static str TypeToStr(Type t);

		explicit operator bool() const { return !m_msg.empty(); }

	private:
		str m_msg = "";		// The error message.
	};

} // cg