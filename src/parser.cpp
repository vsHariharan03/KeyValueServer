#include "parser.h"
#include <vector>
#include <stdexcept>

std::string Parser::readLine(const std::string& s,int &i){

    std::string res;

    int c=i;

    while(i+1<s.size() && s.substr(i,2)!="\r\n"){
    i++;
    }

    res=s.substr(c,i-c);
    i+=2;
    return res;

}

  std::string Parser::toUpperCase(const std::string& s){

    string res;

    for(auto &i : s){
        res+=('a'<=i && i<='z')?(i-'a'+'A'):i;
    }

    return res;
}



Command Parser::parse(const std::string& inp) {

    Command cmd;
    int pos=0;

    std::string s;

    s=readLine(inp,pos);

    readLine(inp,pos);
    cmd.operation=toUpperCase(readLine(inp,pos));

    for(int i=0;i<(stoi(s.substr(1))-1);i++){
    readLine(inp,pos);
    cmd.args.push_back(readLine(inp,pos));
    }

    return cmd;

}