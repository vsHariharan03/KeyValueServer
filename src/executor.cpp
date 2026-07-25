#include "executor.h"
#include "parser.h"
#include <chrono>

std::string Executor::execute(Command& cmd,Database& db){
    if (cmd.operation=="PING"){
        return "+PONG\r\n";
    }

    if (cmd.operation=="ECHO"){
        if (!cmd.args.empty()){
            return "$"+std::to_string(cmd.args[0].size())+"\r\n"+cmd.args[0]+"\r\n";
        } else{
            return "+BRUH\r\n";
        }
    }

    if (cmd.operation=="SET"){
        if (cmd.args.size()<= 2){
            db.set(cmd.args[0],cmd.args[1],-1);
            return "+OK\r\n";
        }

        long long expiryTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();

        if (cmd.args[2][0]=='p'||cmd.args[2][0]=='P'){ // if px or PX
            expiryTime += std::stoll(cmd.args[3]);
        } else{
            expiryTime += std::stoll(cmd.args[3])*1000;
        }

        db.set(cmd.args[0],cmd.args[1],expiryTime);
        return "+OK\r\n";
    }

    if (cmd.operation=="GET"){
        std::string value;
        if (!db.get(cmd.args[0],value)){
            return "$-1\r\n"; 
        }
        return "$" + std::to_string(value.size())+ "\r\n" + value + "\r\n";
    }

    if(cmd.operation=="RPUSH"){
        auto list_key=cmd.args[0];

        int res;
        for(int i=1;i<cmd.args.size();i++)
        res=db.rpush(list_key,cmd.args[i]);
        return ":"+to_string(res)+"\r\n";
    }

    if(cmd.operation=="LPUSH"){
        auto list_key=cmd.args[0];

        int res;
        for(int i=1;i<cmd.args.size();i++)
        res=db.lpush(list_key,cmd.args[i]);
        return ":"+to_string(res)+"\r\n";
    }

    if(cmd.operation=="LLEN"){
        auto list_key=cmd.args[0];
        std::deque<std::string>* arr;

        auto found=db.getList(list_key,arr);

        if(found) return ":"+to_string(arr->size())+"\r\n";
        return ":0\r\n";
    }

    if(cmd.operation=="LPOP"){
        auto list_key=cmd.args[0];
        std::deque<std::string>* arr;

        auto found=db.getList(list_key,arr);

        if(found){

            if(cmd.args.size()==1){
                auto p=*arr->begin();
                arr->pop_front();
                return "$"+to_string(p.size())+"\r\n"+p+"\r\n";
            }
            else{
                int len=stoi(cmd.args[1]);
                len=(len>arr->size())?arr->size():len;
                string out="*"+to_string(len)+"\r\n";
                auto p=*arr->begin();

                for(int i=0;i<len;i++){
                    p=*arr->begin();
                    arr->pop_front();
                    out+="$"+to_string(p.size())+"\r\n"+p+"\r\n";   
                }

                return out;

            }
            }
        return "$-1\r\n";
    }

    if(cmd.operation=="LRANGE"){

        string output;
        auto list_key=cmd.args[0];

        std::deque<std::string>* arr;

        auto found=db.getList(list_key,arr);

        

        if(found){

            int i,j;
            int len=arr->size();

            if(cmd.args[1][0]=='-'){
                i=len-stoi(cmd.args[1].substr(1));
            }
            else
                i=stoi(cmd.args[1]);

            if(i<0) i=0; 
            if(i>=len) return "*0\r\n";
            

            
            if(cmd.args[2][0]=='-'){
                j=len-stoi(cmd.args[2].substr(1))+1;
            }
            else
                j=stoi(cmd.args[2])+1;

            if(j<0) j=0;

            j=(j>=len)?len:j;
            
            if(i>j) return "*0\r\n";

            output+="*"+to_string(j-i)+"\r\n";

            for(int k=i;k<j;k++){
                auto p=*(arr->begin()+k);
                output+="$"+to_string(p.size())+"\r\n"+p+"\r\n";
            }

            return output;

        }

        return "*0\r\n";
    }


    return "+idk boss\r\n";
}