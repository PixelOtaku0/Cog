#pragma once

#include "core.hpp"

namespace cg {

	// A reference to a part of 'CoG' code.
	struct Position {

		Position() = default;
		Position(i32 s, i32 e, i32 c, i32 l);

		i32 start = 0;
		i32 end = 0;
		i32 col = 0;
		i32 line = 0;

        // Advances the position and stores useful information at the same time like the line count, current column, etc.
        void advance(char c);

		// Returns a deep copy of the 'Position'.
		Position copy();
	};


	// The most basic piece of useful information, an atom, or a basic unit of code produced during lexical analysis.
	struct Token {

		enum class Type: u8 {

            NIL,            // Represents emptiness and is always falsey
            INT,            // Represents a positive or negative number whole number.
            FLOAT,          // Represents a positive or negative real number.
            STRING,         // Represents a list of characters.
            KEYWORD,        // Represents a reserved 'word'.
            IDENTIFIER,     // Used when creating variables.

            LPARENTH,       // (
            RPARENTH,       // )
            LSQUARE,        // [
            RSQUARE,        // ]
            LCURL,          // {
            RCURL,          // }

            PLUS,           // +
            MINUS,          // -
            MUL,            // *
            DIV,            // /
            POW,            // **
            MOD,            // %

            EQ,             // =
            EE,             // ==
            NE,             // !=
            GT,             // >
            LT,             // <
            GTE,            // >=
            LTE,            // <=
            BANG,           // !

            BIT_AND,        // &
            BIT_OR,         // |
            BIT_XOR,        // ^
            BIT_NOT,        // ~
            BIT_LSHFT,      // <<
            BIT_RSHFT,      // >>


            COMMA,          // ,
            ARROW,          // ->
            COLON,          // :
            SEMICOLON,      // ;
            DOT,            // .
            DOTDOT,         // ..

            EoF             // [eof]
		};

        Type type = Type::INT;
		Position positiion = {};
		str value = "";

        Token() = default;
        Token(str val, Position pos, Type typ);

        bool matches(Type t, str v) const;
        static str TypeToStr(Type t);
	};



} // cg