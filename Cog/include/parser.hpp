#pragma once

#include "core.hpp"
#include "error.hpp"
#include "lexer.hpp"

namespace cg {

	class SyntaxTree;

	// A single part of the Abstract Syntax tree
	struct Node {

		// SyntaxTree Node Types
		enum class Type : u8 {

			// Expressions
			NilNode,
			NumNode,
			StrNode,
			UnaryOpNode,
			BinOpNode,
			CallNode,
			TernaryOpNode,
			GetItemNode,
			GroupNode,
			VarAccessNode,
			VarAssignNode,

			// Statements
			IfNode,
			WhileNode,
			BlockNode,
			ReturnNode,
			FnDefNode,
			VarDeclareNode,
		};

		// Members
		Type type;
		// TODO: add parent index
		Position position;

		str ToString();

		// TODO: decide whether the rest of this should be static or not.

		// Data storage layouts.
		struct Literal { Token tok; };											// NilNode, NumNode, StrNode, VarAccessNode
		struct UnaryOp { Token op; u32 operand; };
		struct BinaryOp { Token op; u32 left_operand; u32 right_operand; };
		struct Call { Token callee; u32 start; u32 count; };
		// TODO: implement the rest.

		// The data for the specific Node Type.
		std::variant<std::monostate, Literal, UnaryOp, BinaryOp, Call> data;

	private:
		friend class SyntaxTree;
		Node() = default;
	};


	// A tree made up of nodes
	class SyntaxTree {
	public:
		SyntaxTree() = default;

		// Node Factory Methods
		u32 NilNode();
		u32 NumNode(Token tok);
		u32 StrNode(Token tok);
		u32 UnaryOpNode(Token op, u32 operand);
		u32 BinOpNode(Token op, u32 left_operand, u32 right_operand);
		u32 CallNode(Token callee, u32 start, u32 count);
		// TODO: implement the rest.

		std::vector<Node> m_nodes;
	};


	// This is a result from the parser, it can either be an index into tree of nodes or an error.
	struct ParseResult {
		u32 node = 0;
		Err err = {};

	private:
		friend class Parser;

		u32 Register(ParseResult r);
		ParseResult Success(u32 n);
		ParseResult Failure(Err e);
	};



	class Parser {
	public:
		Parser(std::vector<Token> tokenArray);
		std::pair<SyntaxTree, Err> parse();

	private:
		void advance();

		u32 lbp(Token tok);
		ParseResult expr(u32 rbp = 0);
		ParseResult nud(Token tok);
		ParseResult led(Token tok, u32 lhs);

	private:
		i32 m_tokenIndex = -1;
		Token m_currentToken = {};
		std::vector<Token> m_tokenArray;

		SyntaxTree m_SyntaxTree = {};
	};

} // cg