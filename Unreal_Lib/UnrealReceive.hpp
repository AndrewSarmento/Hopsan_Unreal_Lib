/*-----------------------------------------------------------------------------

 Copyright 2017 Hopsan Group

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.


 The full license is available in the file LICENSE.
For details about the 'Hopsan Group' or information about Authors and
Contributors see the HOPSANGROUP and AUTHORS files that are located in
the Hopsan source code root directory.

-----------------------------------------------------------------------------*/

#ifndef UNREALRECEIVE_HPP_INCLUDED
#define UNREALRECEIVE_HPP_INCLUDED

#include <cmath>
#include <sstream>
#include <vector>
#include <string>
#include <cstdio>
#include <cerrno>
#include <cstring>
#include <cstdlib>
#include <sys/types.h>
#include <iostream>
#include <unistd.h>

#include "ComponentEssentials.h"
#include "ComponentUtilities.h"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#endif

using namespace std;

namespace hopsan {

    struct UnrealReceiveData {
        float windheading;
        float windspeed;
        float cmdelevator;
        float cmdaileron;
        float cmdrudder;
        float cmdthrottle;
        float grounddistance;
    };

    class UnrealReceive : public ComponentSignal
    {
    private:
        HString mAddress;
        int mPort;
        int mSocket;
        struct addrinfo* servinfo;

        double* mpWindHeading, * mpWindSpeed, * mpCmdElevator, * mpCmdAileron, * mpCmdRudder, * mpCmdThrottle, * mpGroundDistance;

        UnrealReceiveData mData;

        bool mInitialized; // Flag to check if initialization has been done

    public:
        static Component* Creator()
        {
            return new UnrealReceive();
        }

        UnrealReceive() : mInitialized(false) {} // Constructor to initialize the flag

        void configure()
        {
            addConstant("address", "", "", "localhost", mAddress);
            addConstant("port", "", "", 9999, mPort);

            addOutputVariable("windheading", "", "deg", 0, &mpWindHeading);
            addOutputVariable("windspeed", "", "kt", 0, &mpWindSpeed);
            addOutputVariable("cmdelevator", "", "rad", 0, &mpCmdElevator);
            addOutputVariable("cmdaileron", "", "rad", 0, &mpCmdAileron);
            addOutputVariable("cmdrudder", "", "rad", 0, &mpCmdRudder);
            addOutputVariable("cmdthrottle", "", "m", 0, &mpCmdThrottle);
            addOutputVariable("grounddistance", "", "m", 0, &mpGroundDistance);
            
        }

        void initialize()
        {
            if (mInitialized) return; // Skip initialization if already initialized

            int status;

#ifdef _WIN32
            // Startup WSA
            WSADATA wsaData;
            if ((status = WSAStartup(MAKEWORD(2, 2), &wsaData)) != 0) {
                stopSimulation("WSAStartup() failed: " + to_hstring(gai_strerror(status)));
                return;
            }
#endif

            // Get address and port for Unreal
            struct addrinfo hints;
            memset(&hints, 0, sizeof(hints));
            hints.ai_family = AF_INET; // Use AF_INET for IPv4 addresses
            hints.ai_socktype = SOCK_DGRAM; // Use SOCK_DGRAM for UDP sockets

            // Convert port to string using stringstream
            std::stringstream ss;
            ss << mPort;
            std::string portStr = ss.str();

            if ((status = getaddrinfo(mAddress.c_str(), portStr.c_str(), &hints, &servinfo)) != 0) {
                stopSimulation("getaddrinfo() failed: " + to_hstring(gai_strerror(status)));
#ifdef _WIN32
                WSACleanup();
#endif
                return;
            }

            // Create socket
            if ((mSocket = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol)) == -1) {
                stopSimulation("socket() failed: " + to_hstring(errno) + " (" + to_hstring(strerror(errno)) + ")");
                freeaddrinfo(servinfo);
#ifdef _WIN32
                WSACleanup();
#endif
                return;
            }

            // Optional: Set socket options
            int opt = 1;
            if (setsockopt(mSocket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)) < 0) {
                stopSimulation("setsockopt() failed: " + to_hstring(errno) + " (" + to_hstring(strerror(errno)) + ")");
                return;
            }

            // Debugging: Print the address and port
            std::cout << "Binding to address: " << mAddress.c_str() << ", Port: " << mPort << std::endl;

            // Bind to the socket
            if ((status = bind(mSocket, servinfo->ai_addr, servinfo->ai_addrlen)) < 0) {
#ifdef _WIN32
                closesocket(mSocket);
#else
                close(mSocket);
#endif
                stopSimulation("bind() failed: " + to_hstring(errno) + " (" + to_hstring(strerror(errno)) + ")");
                freeaddrinfo(servinfo);
#ifdef _WIN32
                WSACleanup();
#endif
                return;
            }

            freeaddrinfo(servinfo);

            mInitialized = true; // Mark as initialized
        }

        void simulateOneTimestep()
        {
            // Ensure initialization has been done
            initialize();

            struct sockaddr_in si_other;
            socklen_t slen = sizeof(si_other); // Use socklen_t instead of int for portability

            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(mSocket, &fds);
            struct timeval timeout;
            timeout.tv_sec = 0;
            timeout.tv_usec = mTimestep * 1e5;	//= mTimestep*0.1 in microseconds
            int n = select(mSocket + 1, &fds, NULL, NULL, &timeout);
            if (n <= 0) {
                return;
            }
            recvfrom(mSocket, (char*)(&mData), sizeof(mData), 0, (struct sockaddr*)&si_other, &slen);

            (*mpWindHeading) = mData.windheading;
            (*mpWindSpeed) = mData.windspeed;
            (*mpCmdElevator) = mData.cmdelevator;
            (*mpCmdAileron) = mData.cmdaileron;
            (*mpCmdRudder) = mData.cmdrudder;
            (*mpCmdThrottle) = mData.cmdthrottle;
            (*mpGroundDistance) = mData.grounddistance;
        }

        void finalize()
        {
#ifdef _WIN32
            closesocket(mSocket);
            WSACleanup();
#else
            close(mSocket);
#endif
            mInitialized = false; // Reset the flag for potential future re-initialization
        }

    };
}

#endif // UNREALRECEIVE_HPP_INCLUDED
