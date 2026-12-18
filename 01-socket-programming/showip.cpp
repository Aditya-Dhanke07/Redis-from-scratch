
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
using namespace std;


int main(int argc, char *argv[]){
    if(argc != 2){
        
        return EXIT_FAILURE;
    }
    const char *hostname = argv[1];
    struct addrinfo hints;
    struct addrinfo *res;
    memset(&hints,0,sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    

    int status = getaddrinfo(hostname,NULL,&hints,&res);
    struct addrinfo *temp = res;

    while(temp != NULL){
        
        cout<<"type:"<<temp->ai_socktype<<endl;
        cout<<"family:"<<temp->ai_family<<endl;

        char address_string[INET6_ADDRSTRLEN];
        void * addr;
        if(temp->ai_family == AF_INET){
            addr = &((struct sockaddr_in *)temp->ai_addr)->sin_addr;
        }else{
            addr = &((struct sockaddr_in6 *)temp->ai_addr)->sin6_addr;
        }
        inet_ntop(temp->ai_family,addr,address_string,INET6_ADDRSTRLEN);
        temp = temp->ai_next;
        cout<<address_string;
    }



}