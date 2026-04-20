#pragma once

#include "core.hpp"
#include "error.hpp"

namespace cg {

    // The keywords in the language.
    constexpr u64 KeywordCount = 10;
    extern const std::array<str, KeywordCount> KEYWORDS;

	// A reference to a part of 'CoG' source code.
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
            TRUE,           // Represents true
            FALSE,          // Represents false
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
            DIV,            // /
            MUL,            // *
            MOD,            // %
            POW,            // **

            BIT_AND,        // &
            BIT_OR,         // |
            BIT_XOR,        // ^
            BIT_NOT,        // ~
            BIT_RSHFT,      // >>
            BIT_LSHFT,      // <<

            EQ,             // =

            EE,             // ==
            NE,             // !=
            GT,             // >
            GTE,            // >=
            LT,             // <
            LTE,            // <=
            
            NOT,            // !
            AND,            // &&
            OR,             // ||
            
            QUERY,          // ?
            COMMA,          // ,
            COLON,          // :
            SEMICOLON,      // ;
            DOT,            // .
            DOTDOT,         // ..
            ARROW,          // ->

            EoF             // [eof]
		};

        Type type = Type::EoF;
		Position position = {};
        vstr value = {};

        Token() = default;
        Token(str val, Position pos, Type typ);

        bool matches(Type t, str v) const;
        static str TypeToStr(Type t);
	};

    // pre-defined literal types
    extern const std::unordered_map<str, Token::Type> literalTypes;


    // This is a result from the lexer, it can either be a list of tokens or an error.
    struct LexerResult {
        std::vector<Token> tokenArray;
        Err err;
    };

    // Generates and array of lexemes from a source file.
    class Lexer {
    public:
        Lexer() = delete;
        Lexer(str fileName, str inputText);
        LexerResult genTokens();

    private:
        void advance();                                                         // Advance the position
        char peek(i32 offset = 1);                                              // Peek a char a certain offset away
        vstr getView(u64 size = 1);                                             // Create a view of the inputText from the current position

        Token makeNumber();                                                     // Makes an INT or FLOAT token
        Token makeString();                                                     // Makes a STRING token
        Token makeIdentifier();                                                 // Makes an IDENTIFIER or KEYWORD token
        Token makeOneCharToken(Token::Type T);                                  // Makes a 1 charcter token
        Token makeTwoCharToken(Token::Type T1, char checkT2, Token::Type T2);   // Makes a 2 character token.

    private:
        char m_current_char;
        str m_fileName;
        str m_inputText;
        Position m_pos;
    };



} // cg