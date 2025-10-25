#pragma once


#include <string>
#include <map>
#include <memory>
#include <uuid/uuid.h>

namespace rtmp {

struct StreamInfo {
    std::string uuid;
    std::string rx_path;  // /stream/{uuid}/rx
    std::string tx_path;  // /stream/{uuid}/tx
};

class RTMPServer {
public:
    RTMPServer();
    ~RTMPServer();

    // Server management
    bool start(uint16_t port = 1935);
    void stop();
    bool is_running() const;

    // Stream management
    StreamInfo create_stream(const std::string& uuid);
    StreamInfo get_stream(const std::string& uuid) const;
    bool delete_stream(const std::string& uuid);
    
    // Helper functions
    static std::string generate_uuid();

private:
    bool running_;
    uint16_t port_;
    std::map<std::string, StreamInfo> streams_;
};

}  // namespace rtmp
