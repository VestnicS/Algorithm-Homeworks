#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <set>
#include <algorithm>
#include <map>
#include <bitset>
#include "Windows.h"

struct Node
{
	unsigned char symbol = 0;
	Node* left = nullptr, * right = nullptr;
};

struct setComp
{
	bool operator() (const std::pair<int, Node*>& a, const std::pair<int, Node*>& b) const
	{
		return a.first < b.first;
	}
};

void getSymbolsCounts(std::map<unsigned char, int>& counts, std::string& text)
{
	for (int i = 0; i < text.size(); i++)
	{
		counts[text[i]]++;
	}
	return;
}

void createNodes(std::multiset<std::pair<int, Node*>, setComp>& nodes, std::map<unsigned char, int>& counts)
{
	for (auto v : counts)
	{
		Node* q = new Node;
		q->symbol = v.first;
		nodes.insert({v.second, q});
	}
}

Node* createNodesTree(std::multiset<std::pair<int, Node*>, setComp>& nodes)
{
	Node* result;
	while (nodes.size() > 1)
	{
		int first_count, second_count;
		Node* first = (*nodes.begin()).second;
		first_count = (*nodes.begin()).first;
		nodes.erase(nodes.begin());
		Node* second = (*nodes.begin()).second;
		second_count = (*nodes.begin()).first;
		nodes.erase(nodes.begin());

		Node* new_nodes = new Node;
		new_nodes->left = first, new_nodes->right = second;
		nodes.insert({ first_count + second_count , new_nodes});
	}
	result = (*nodes.begin()).second;
	return result;
}

void out(Node* root, std::string code)
{

	if (root->symbol)
	{
		if(abs(root->symbol) > ' ')
			std::cout << root->symbol << " " << code << '\n';
		else
			std::cout << (int)root->symbol << " " << code << '\n';
		return;
	}

	out(root->left, code + "0");
	out(root->right, code + "1");
	return;
}

void getSymbolCode(Node* root, std::string code, std::map<unsigned char, std::string>& symbols_code)
{

	if (root->symbol)
	{
		symbols_code[root->symbol] = code;
		return;
	}

	getSymbolCode(root->left, code + "0", symbols_code);
	getSymbolCode(root->right, code + "1", symbols_code);
	return;
}

std::string getCharCode(int symbol)
{
	std::string result = "";

	while (symbol)
	{
		result += (symbol & 1) + '0';
		symbol >>= 1;
	}
	std::reverse(result.begin(), result.end());
	return result;
}

std::string encodeText(std::string& text, std::map<unsigned char, std::string>& symbols_code)
{
	std::string result;
	for (int i = 0; i < text.size(); i++)
	{
		result += symbols_code[text[i]];
	}
	return result;
}

int byteCode(std::string& code, int index)
{
	int result = code[index] - '0';
	for (int i = index + 1; i < code.size() && i < index + 8; i++)
	{
		result = (result << 1) | (code[i] - '0');
	}
	return result;
}

void outputInBinaryFile(std::string path, std::string& code)
{
	const unsigned char size = 0;
	std::ofstream fout(path, std::ios_base::binary);

	for (int i = 0; i < code.size(); i += 8)
	{
		int byte = byteCode(code, i);
		fout.write((char*)&byte, sizeof(size));
	}
	fout.close();
}

void code_function()
{
	std::ifstream fin("in.txt");
	std::string text;
	std::getline(fin, text, '\0');
	fin.close();
	if (text.size() == 0)
		return;

	std::map<unsigned char, int> counts;
	getSymbolsCounts(counts, text);

	std::multiset<std::pair<int, Node*>, setComp> nodes;
	createNodes(nodes, counts);

	Node* codeTree = createNodesTree(nodes);
	std::string code;
	std::map<unsigned char, std::string> symbols_code;
	getSymbolCode(codeTree, code, symbols_code);
	
	std::string encode_text = encodeText(text, symbols_code);
	std::string code_out = getCharCode(encode_text.size()) + encode_text;
	while (code_out.size() % 8)
		code_out += '0';
	outputInBinaryFile("encode text.bin", code_out);
}

int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	setlocale(LC_ALL, "rus");
	code_function();
}