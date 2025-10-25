#include "rtmp_server.h"
#include <iostream>
#include <sstream>

namespace rtmp
{

    RTMPServer::RTMPServer() : running_(false), port_(1935) {}

    RTMPServer::~RTMPServer()
    {
        if (running_)
        {
            stop();
        }
    }

    bool RTMPServer::start(uint16_t port)
    {
        if (running_)
        {
            std::cerr << "RTMP server is already running" << std::endl;
            return false;
        }

        port_ = port;
        running_ = true;
        std::cout << "RTMP server started on port " << port_ << std::endl;
        return true;
    }

    void RTMPServer::stop()
    {
        if (running_)
        {
            running_ = false;
            streams_.clear();
            std::cout << "RTMP server stopped" << std::endl;
        }
    }

    bool RTMPServer::is_running() const
    {
        return running_;
    }

    StreamInfo RTMPServer::create_stream(const std::string &uuid)
    {
        if (!running_)
        {
            std::cerr << "RTMP server is not running" << std::endl;
            return StreamInfo();
        }

        StreamInfo info;
        info.uuid = uuid;
        info.rx_path = "/stream/" + uuid + "/rx";
        info.tx_path = "/stream/" + uuid + "/tx";

        streams_[uuid] = info;
        std::cout << "Stream created: " << uuid << std::endl;
        std::cout << "  RX path: " << info.rx_path << std::endl;
        std::cout << "  TX path: " << info.tx_path << std::endl;

        return info;
    }

    StreamInfo RTMPServer::get_stream(const std::string &uuid) const
    {
        auto it = streams_.find(uuid);
        if (it != streams_.end())
        {
            return it->second;
        }
        return StreamInfo();
    }

    bool RTMPServer::delete_stream(const std::string &uuid)
    {
        auto it = streams_.find(uuid);
        if (it != streams_.end())
        {
            streams_.erase(it);
            std::cout << "Stream deleted: " << uuid << std::endl;
            return true;
        }
        std::cerr << "Stream not found: " << uuid << std::endl;
        return false;
    }

    std::string RTMPServer::generate_uuid()
    {
        uuid_t uuid;
        uuid_generate(uuid);

        char uuid_str[37];
        uuid_unparse(uuid, uuid_str);

        return std::string(uuid_str);
    }

} // namespace rtmp
