#include<iostream>
#include<enet/enet.h>

#include <string>
#include <cstring>
#include <map>

//Client's message class 
class ClientData
{
    private:
        int m_id;
        std::string m_username;

    public:
        ClientData(int id) : m_id(id) {}
        void SetUsername(std::string username) { m_username = username;}

        int GetID(){ return m_id; }
        std::string GetUsername(){ return m_username; }

};
//Map to store client data package and its ID 
std::map<int, ClientData*> client_map;
//Broadcast message to all the clients connecting
void BroadcastPacket(ENetHost* server, const char* data)
{
    ENetPacket* packet = enet_packet_create(data, strlen(data) + 1, ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(server, 0, packet);
}
//Send packet to the client need to receive 
void SendPacket(ENetPeer* peer, const char* data)
{
    ENetPacket* packet = enet_packet_create(data, strlen(data) + 1, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, packet);
}

void ParseData(ENetHost* server, int id, char* data)
{
    //std::cout << "PARSE: " << data << "\n";

    int data_type;
    sscanf(data, "%d|", &data_type);

    switch(data_type)
    {
        case 1: //normal messages from client 
        {
            char msg[80];
            sscanf(data, "%*d|%[^|]", &msg); //ignore id, get message 
            char send_data[1024] = {'\0'};
            sprintf(send_data, "1|%d|%s", id, msg); //pass the id and the message to the data need to send 
            BroadcastPacket(server, send_data);
            break;
        }  
        case 2: // send id to the client 
        {
            char username[80];
            sscanf(data, "2|%[^\n]", &username); //take the username 

            char send_data[1024] = {'\0'};
            sprintf(send_data, "2|%d|%s", id, username); //pass the id and username to the data need to send 
            // std::cout << "SEND: " << send_data << "\n";

            BroadcastPacket(server, send_data); //send to all the clients 
            client_map[id]->SetUsername(username); //set the client's name of the map managed 
            break;
        }
    }
}

int main(int argc, char ** argv)
{
    if(enet_initialize() != 0)
    {
        fprintf(stderr, "An error occured while initializing ENet.\n");
        return EXIT_FAILURE;
    }
    atexit(enet_deinitialize);

    ENetAddress address;
    ENetHost* server;
    ENetEvent event;

    address.host = ENET_HOST_ANY;
    address.port = 7777;

    server =  enet_host_create(&address, 32, 1, 0, 0);

    if(server == NULL)
    {
        fprintf(stderr, "An error occured while trying to create an ENet server host!\n");
        return EXIT_FAILURE;
    }

    //GAME LOOP START
    int new_player_id = 0;
    while(true)
    {
        while(enet_host_service(server, &event, 1000) > 0)
        {
            switch(event.type)
            {
                case ENET_EVENT_TYPE_CONNECT:
                {
                    printf("A new client connected from %x:%u.\n",
                            event.peer->address.host,
                            event.peer->address.port);
                        
                            for(auto const& x : client_map)
                            {
                                char send_data[1024] = {'\0'};
                                sprintf(send_data, "2|%d|%s", x.first, x.second->GetUsername().c_str());
                                BroadcastPacket(server, send_data); //send the information of connected clients to all the clients
                            }
                        new_player_id++; //each time a new client is connected, ID increments 
                        client_map[new_player_id] = new ClientData(new_player_id); //create new client and stores in map 
                        event.peer->data = client_map[new_player_id]; 
 
                        char data_to_send[126] = {'\0'};
                        sprintf(data_to_send, "3|%d", new_player_id); //pass the ID to the data need to send to the client 
                        SendPacket(event.peer, data_to_send);
                    break;
                }
                case ENET_EVENT_TYPE_RECEIVE:
                {
                    printf("A packet of length %u containing %s was received from %u on channel %u.\n",
                            event.packet->dataLength,
                            event.packet->data,
                            event.peer->address.port,
                            event.channelID);

                            ParseData(server, static_cast<ClientData*>(event.peer->data)->GetID(), event.packet->data); 
                            enet_packet_destroy(event.packet);
                    break;
                }
                case ENET_EVENT_TYPE_DISCONNECT: 
                {
                    printf ("%x:%u disconnected.\n", 
                        event.peer -> address.host,
                        event.peer -> address.port);
                            /* Reset the peer's client information. */
					char disconnected_data[126] = {'\0'};
                    sprintf(disconnected_data, "4|%d", static_cast<ClientData*>(event.peer->data)->GetID());
                    BroadcastPacket(server, disconnected_data);
                    
                    
                    event.peer->data = NULL;
                    break;
                }
            }
        }
    }
    //GAME LOOP END
    enet_host_destroy(server);

    return EXIT_SUCCESS;
}