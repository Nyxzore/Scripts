#include <iostream>
#include <vector>
struct sum{
    int index;
    //assume all run to infinity since these are power series
    int coeff_indx;
    int degree_of_product;
    int x_power;
    
    sum(int i, int c, int d, int p) : index(i), coeff_indx(c), degree_of_product(d), x_power(p) {}
    sum(int degree_of_differentiation) {
        index = degree_of_differentiation;
        coeff_indx = 0;
        degree_of_product = degree_of_differentiation;
        x_power = -degree_of_differentiation;
    }

    void differentiate(){
    index++;
    degree_of_product++;
    x_power--;
    }

    void shift(int shift_amount){
    index += shift_amount;
    coeff_indx += -shift_amount;
    x_power -= shift_amount;
    }

    std::string product_term(){
        std::string result = "";
        for(int i=0; i<degree_of_product; i++){
            if (-i+coeff_indx>0)
                result = result + "(n+" + std::to_string(-i+coeff_indx) + ")"; 
            else if (-i+coeff_indx<0)
            result = result + "(n" + std::to_string(-i+coeff_indx) + ")"; 
            else
                result = result + "(n)"; 
        }
        return result;
    }

    void print(){
        std::cout << "$$\\sum_{n=" << index << "}^{\\infty} C_{n"; 
        if (coeff_indx != 0)
        std::cout<< '+' << coeff_indx;
        std::cout << "}" << product_term() << "x^{n"; 
        if (x_power != 0)
            if (x_power >0)
                std::cout<< '+' << x_power;
            else 
            std::cout<< x_power;
        std:: cout << "}$$ \\\\";
    }
};

std::string distribute(const std::string& s) {
    std::string result_equation = "";
    
    for(int i = 0; i < s.size(); i++) {
        if (s[i] == ')') {
            std::string derivative = "";
            std::string extracted_polynomial = "";
            
            int end_of_derivative = i; 
            for(int j = i + 1; j < s.size(); j++) {
                if (s[j] != '\'' && s[j] != 'y') break;
                derivative += s[j];
                end_of_derivative = j;
            }
        
            int start_of_poly = i;
            for(int j = i - 1; j >= 0; j--) {
                if (s[j] == '(') {
                    start_of_poly = j; 
                    break;
                }
                extracted_polynomial = s[j] + extracted_polynomial;
            }

            std::string sign = "";
            if (start_of_poly > 0) {
                char prev_char = s[start_of_poly - 1];
                if (prev_char == '+' || prev_char == '-') {
                    sign = prev_char;
                }
            }
            
            if (!sign.empty() && !result_equation.empty()) {
                result_equation += sign;
            } else if (sign == "-" && result_equation.empty()) {
                result_equation += "-"; 
            } else if (!result_equation.empty()) {
                result_equation += "+"; 
            }

            std::string current_subterm = "";
            for (int k = 0; k < extracted_polynomial.size(); k++) {
                char c = extracted_polynomial[k];
                
                if ((c == '+' || c == '-') && k > 0) {
                    result_equation += current_subterm + derivative; 
                    result_equation += c;                            
                    current_subterm = "";                            
                } else {
                    current_subterm += c;
                }
            }
            result_equation += current_subterm + derivative; 
            
            i = end_of_derivative;
        }
    }
    
    return result_equation;
}

std::vector<sum> string_to_sums(std::string& s){

}

int main(){    
    std::string equation;
    std:: getline(std:: cin, equation);\
    string_to_sums(equation);
    std::string x = distribute(equation);
    std :: cout << x;
    
    return 0;
}  