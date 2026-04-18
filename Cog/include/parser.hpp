#pragma once

#include "core.hpp"
#include "error.hpp"
#include "lexer.hpp"

namespace cg {

	constexpr u32 NodeNull = 0xFFFFFFFF;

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

		} type = Type::NilNode;

		static str TypeToStr(Type type);

		// Data storage layouts.
		struct UnaryOp { u32 operand; };
		struct BinaryOp { u32 left_operand; u32 right_operand; };
		struct Call { u32 callee; u32 start; u32 count; };
		struct Assignment { u32 target; u32 expression; };
		struct Ternary { u32 condition; u32 then_expr; u32 else_expr; };
		struct GetItem { u32 target; u32 index; };
		struct Group { u32 start; u32 count; };
		struct VarDeclare { u32 start; u32 count; };
		struct FnDef { u32 target; u32 start; u32 count; u32 block; };
		struct IfStmt { u32 start; u32 count; u32 else_block; };
		struct WhileStmt { u32 condition; u32 block; };
		struct ReturnStmt { u32 expression; };
		struct Block { u32 start; u32 count; };

		// The data for the specific Node Type.
		std::variant<std::monostate, UnaryOp, BinaryOp, Call, Assignment, Ternary, GetItem, Group, VarDeclare, FnDef, IfStmt, WhileStmt, ReturnStmt, Block> data;

	private:
		friend class SyntaxTree;
		Node() = default;
	};


	// A tree made up of nodes
	class SyntaxTree {
	public:
		SyntaxTree() = delete;
		SyntaxTree(std::vector<Token>& tokens);

		// Debug information
		struct DBG {
			Token op_tok = {};
			Position pos;
		};

		// Node Factory Methods
		u32 NilNode();
		u32 NumNode(Token tok);
		u32 StrNode(Token tok);
		u32 VarAccessNode(Token tok);
		u32 UnaryOpNode(Token op, u32 operand);
		u32 BinOpNode(Token op, u32 left_operand, u32 right_operand);
		u32 CallNode(u32 callee, u32 start, u32 count);
		u32 VarAssignNode(u32 target, u32 expression);
		u32 TernaryOpNode(u32 condition, u32 then_expr, u32 else_expr);
		u32 GetItemNode(u32 target, u32 idx);
		u32 GroupItemNode(u32 start, u32 count);

		u32 VarDeclareNode(u32 start, u32 count);
		u32 FnDefNode(u32 target, u32 start, u32 count, u32 block);
		u32 IfNode(u32 start, u32 count, u32 else_block);
		u32 WhileNode(u32 condition, u32 block);
		u32 ReturnNode(u32 expression);
		u32 BlockNode(u32 start, u32 count);

		str ToString(str& inputText);
		str NodeDump(u32 index, str& inputText, u32 indent = 0);

		u32 m_root = 0;
		std::vector<DBG> m_debugInfo;
		std::vector<Node> m_nodes;
		std::vector<u32> m_nodeIndices;
		std::vector<u32> m_identifierIndices;
		std::vector<Token>& m_tokens;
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

		// Expression Parsing (Pratt-Parsing)
		u32 lbp(Token tok);
		ParseResult expr(u32 rbp = 0);
		ParseResult nud(Token tok);
		ParseResult led(Token tok, u32 lhs);

		// Statement Parsing (Recursive Descent)
		ParseResult stmt();
		ParseResult expr_stmt();
		ParseResult let_stmt();
		ParseResult fndef_stmt();
		ParseResult if_stmt();
		ParseResult for_stmt();
		ParseResult while_stmt();
		ParseResult return_stmt();
		ParseResult block();

	private:
		i32 m_tokenIndex = -1;
		Token m_currentToken = {};
		std::vector<Token> m_tokenArray;

		SyntaxTree m_SyntaxTree;
	};

} // cg