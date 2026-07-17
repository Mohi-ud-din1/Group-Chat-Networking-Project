#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <cstring>
#include <string>
#include <thread>
void statu(int status){
    if(status != 0){
        std::cout  << "Failed to get information " << std::endl;
    }else{
        std::cout << " Get the information" << std::endl;
    }
}

struct addrinfo *getinfo(){
    struct addrinfo hints;
    memset(&hints,0,sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo *result;
    int status = getaddrinfo("127.0.0.1","8040",&hints,&result);
    statu(status);
    return result;
    
    
}
int CreateIPv4Socket(struct addrinfo *result){
    int socketfd = socket(result->ai_family,result->ai_socktype,0);
    return socketfd;

}
void Recieveloop(int socketfd){
    char buff[4096];
    while(true){
        int bytes = recv(socketfd,buff,4096,0);
        if(bytes > 0){
            buff[bytes] = '\0';
            std::cout << buff << std::endl;
        }else if(bytes <= 0){
            std::cout << "Client disconnected " << std::endl;
            close(socketfd);
            break;
            
        }
    }
}
void Sendloop(int socketfd){
    std::string message;
    while(true){
        getline(std::cin,message);
        send(socketfd,message.c_str(),message.length(),0);
        if(message == "exit"){
            close(socketfd);
            break;
        }
    }
}
int connection(int socketfd,struct addrinfo *result){

    int connection = connect(socketfd,result->ai_addr,result->ai_addrlen);
    return connection;
  

}
int main(){
    std::cout << "Hello world " << std::endl;

    
    struct addrinfo *result = getinfo();
    int socketfd = CreateIPv4Socket(result);
    if(socketfd == -1){
        std::cout << "failed to create socket " << std::endl;
        return -1;
    }else{
        std::cout << "socket is created " << std::endl;
    }
    int connect = connection(socketfd,result);
    if( connect == -1){
        std::cout << "Failed to connect " << std::endl;
    }else{
        std::cout << "Connection successfull " << std::endl;
    }
    freeaddrinfo(result);
    std::thread reciver(Recieveloop,socketfd);
    std::thread sender(Sendloop,socketfd);
    reciver.join();
    sender.join();

  

    return 0;
}