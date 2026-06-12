//Author: Mirza Ayan Baig
//Date: 05/29/2026

//Header file for BST Project

#pragma once
#include <string>

using namespace std;

class BST
{
//Public has all the functions accessible to the user.
public:
	BST();
	void insert(string string_to_search);	
	void remove(string);	    
	string search(string string_to_find);
	string min();			        
	string max();						
	string next(string string_to_find);	
	string prev(string string_to_find);
	void list();
	string get_parent(string string_to_find);
	void child(string string_to_find);
	void clear();
	void help();
	void quit();

	//Private has all the functions accessible to the program to make it work.
private:
	struct node
	{
		string key;
		int frequency = 1;
		node* left_child = NULL;
		node* right_child = NULL;
		node* parent /*previous*/ = NULL;
	};
	node* find(string string_to_find);
	void clear(node*);
	void list(node* current, int& count);
	node* parent = NULL;
};
