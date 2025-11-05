/*
EECS 348 Lab 10
String Based Calculator 
Inputs: file with two string-formatted numbers per line 
Outputs: Summation of two numbers 
-------------------------------------------------------
Collaborators: ACM 
Author: Aaron Amons
Date Created: 10/28/25
*/

//AUTHORED BY: Author
//libraries
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//function to remove leading + and unnecessary 0's 
string clean_num(string s) {
    //AUTHORED BY: ACM 
    //remove space if any
    while (s.length() > 0 && s[0] == ' ') s = s.substr(1);
    while (s.length() > 0 && s[s.length() - 1] == ' ') s = s.substr(0, s.length() - 1);

    //AUTHORED BY: Author 
    //handle sign
    bool is_neg = false;
    if(s[0] == '-'){
        is_neg = true;
        s = s.substr(1);
    } 
    else if (s[0] == '+'){
        s = s.substr(1);
    }

    //rmv leading zeros
    int i = 0;
    while (i < (int)s.length() - 1 && s[i] == '0' && s[i + 1] != '.')
        i++;
    s = s.substr(i); //AUTHORED BY: ACM
    if (is_neg)
        s = "-" + s;
    return s;
}
//AUTHORED BY: Author
//check if string is in valid double format
bool valid_double(string s) {
    if(s == ""){ 
        return false; 
    }
    int len = s.length();
    int i =0;
    bool has_dot = false;
    bool has_digit = false;

    //optional sign
    if(s[0] == '+' || s[0] == '-'){
        if (len == 1) return false;
        i = 1;
    }

    for(; i < len; i++) {
        char c = s[i];
        if (c == '.') {
            //only allow one dot 
            //dot not at start or end 
            if(has_dot || i == 0 || i == len - 1){
                return false;
            }
            has_dot = true;
        } 
        else if (c >= '0' && c <= '9') {
            has_digit = true;
        } 
        else{
            return false;
        }
    }
    return has_digit;
}

//split number string 
//integer part and fractional part 
void split_num(string s, string &int_part, string &frac_part) {
    int dot_pos = -1;
    for(int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '.') {
            dot_pos = i;
            break;
        }
    }
    if(dot_pos == -1){
        int_part = s;
        frac_part = "";
    } 
    else{
        int_part = s.substr(0, dot_pos);
        frac_part = s.substr(dot_pos + 1);
    }
}

//make int and frac lenghts equal by padding zeros 
void make_parts_equal(string &int_a, string &frac_a, string &int_b, string &frac_b) {
    //match fraction lenghts
    while (frac_a.length() < frac_b.length()) frac_a += '0';
    while (frac_b.length() < frac_a.length()) frac_b += '0';
    //match int lenghts
    while (int_a.length() < int_b.length()) int_a = "0" + int_a;
    while (int_b.length() < int_a.length()) int_b = "0" + int_b;
}

//add two positive string nums
string add_strings(string a, string b) {
    string int_a, frac_a, int_b, frac_b;
    split_num(a, int_a, frac_a);
    split_num(b, int_b, frac_b);
    make_parts_equal(int_a, frac_a, int_b, frac_b);

    //add fraction part
    string frac_res = "";
    int carry = 0;

    for (int i =(int)frac_a.length() - 1; i >= 0; i--){
        int sum = (frac_a[i] - '0') + (frac_b[i] - '0') + carry;
        carry = sum / 10;
        char digit = (sum % 10) + '0';
        frac_res = digit + frac_res;
    }

    //add int part 
    string int_res = "" ;
    for(int i = (int)int_a.length() - 1; i >= 0; i--) {
        int sum = (int_a[i] - '0') + (int_b[i] - '0') + carry;
        carry = sum / 10;
        char digit = (sum% 10) + '0';
        int_res = digit + int_res;
    }

    if (carry > 0) {
        int_res = "1" + int_res;
    }
    //rmv trailing zeros in fraction part
    while (frac_res.length() > 0 && frac_res[frac_res.length() - 1] == '0'){
        frac_res = frac_res.substr(0, frac_res.length() - 1);
    }
    if (frac_res.length() > 0){
        return int_res + "." + frac_res;
    }
    else {
        return int_res;
    }
}

//compare two positive string nums (returns 1, 0, or -1)
int compare_str(string a, string b) {
    string int_a, frac_a, int_b, frac_b;
    split_num(a, int_a, frac_a);
    split_num(b, int_b, frac_b);
    make_parts_equal(int_a, frac_a, int_b, frac_b);
    if (int_a > int_b){
        return 1;
    }
    if (int_a < int_b){ 
        return -1;
    }
    if (frac_a > frac_b){
        return 1;
    }
    if (frac_a < frac_b){
        return -1;
    }

    return 0;
}



//subtract two pos nums; assume a >= b
string subtract_strings(string a, string b){
    string int_a, frac_a, int_b, frac_b;
    split_num(a, int_a, frac_a);
    split_num(b, int_b, frac_b);
    make_parts_equal(int_a, frac_a, int_b, frac_b);
    string frac_res = "";
    int borrow = 0;

    //subtract fractional part
    for(int i = (int)frac_a.length() - 1; i >= 0; i--){
        int top = (frac_a[i] - '0') - borrow;
        int bottom = (frac_b[i] - '0');
        if (top < bottom){
            top += 10;
            borrow = 1;
        } 
        else {
            borrow = 0;
        }
        int diff = top - bottom;
        frac_res = (char)(diff + '0') + frac_res;
    }
    //subtract int part
    string int_res = "";
    for (int i = (int)int_a.length() - 1; i >= 0; i--) {
        int top = (int_a[i] - '0') - borrow;
        int bottom = (int_b[i] - '0');
        if (top < bottom) {
            top += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        int diff = top - bottom;
        int_res = (char)(diff + '0') + int_res;
    }
    //rmv leading zeros in int 
    int idx = 0;
    while(idx <(int)int_res.length() - 1&& int_res[idx] == '0')
        idx++;
    int_res = int_res.substr(idx);
    //remove trailing zeros in fraction 
    while (frac_res.length() > 0 && frac_res[frac_res.length() - 1] == '0'){
        frac_res = frac_res.substr(0, frac_res.length() - 1);
    }
    if (frac_res.length() > 0){
        return int_res + "." + frac_res;
    }
    else{
        return int_res;
    }
}


//handle signs
//decide whether to add or subtract
string add_with_sign(string a, string b)
{
    bool neg_a = false, neg_b = false;
    if (a[0] == '-') { neg_a = true; a = a.substr(1); }
    if (b[0] == '-') { neg_b = true; b = b.substr(1); }

    if (neg_a == neg_b) {
        //same signs = add 
        string result = add_strings(a, b);
        if (neg_a) result = "-" + result;
        return result;
    } 
    else{
        //diff signs = sub
        int cmp = compare_str(a, b);
        if (cmp == 0){
            return "0";
        }
        string result;
        if(cmp > 0) {
            result = subtract_strings(a, b);
        }
        else{
            result = subtract_strings(b, a);
        }
        if(cmp > 0 && neg_a){
            result = "-" + result;
        }
        if (cmp < 0 && neg_b) {
            result = "-" + result;
        }
        return result;
    }
}


//main program
//process file
int main() {
    string filename;
    cout <<"Enter input filename: ";
    cin >> filename;
    ifstream file(filename.c_str());
    if (!file) {
        cout << "Error: Could not open file." << endl;
        return 1;
    }
    string num1, num2;
    int line_num = 1;
    while (file >> num1 >> num2) {
        cout << "Line "<< line_num << ": ";
        if(!valid_double(num1)|| !valid_double(num2)){
            cout << "Invalid number(s)" << endl;
        } 
        //AUTHORED BY: ACM 
        else{
            num1 = clean_num(num1);
            num2 = clean_num(num2);
            string res = add_with_sign(num1, num2);
            cout << num1 << " + " <<num2 << " = " << res << endl;
        }
        line_num++;
    }
    //AUTHORED BY: Author
    file.close();
    return 0;
}
