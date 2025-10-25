#include <iostream>
#include <signal.h>
#include "rtmp/rtmp_server.h"

// Global pointer để handle signal
rtmp::RTMPServer* g_server = nullptr;

void signal_handler(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        std::cout << "\nShutting down server..." << std::endl;
        if (g_server && g_server->is_running()) {
            g_server->stop();
        }
        exit(0);
    }
}

int main() {
    std::cout << "Starting RTMP Server..." << std::endl;

    // Tạo RTMP server instance
    rtmp::RTMPServer server;
    g_server = &server;

    // Setup signal handler để xử lý graceful shutdown
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    // Start RTMP server trên port 1935
    if (!server.start(1935)) {
        std::cerr << "Failed to start RTMP server" << std::endl;
        return 1;
    }

    // Ví dụ: Tạo stream với UUID
    std::string stream_uuid = rtmp::RTMPServer::generate_uuid();
    std::cout << "\nGenerated UUID: " << stream_uuid << std::endl;
    
    rtmp::StreamInfo stream = server.create_stream(stream_uuid);
    std::cout << "Stream Info:" << std::endl;
    std::cout << "  UUID: " << stream.uuid << std::endl;
    std::cout << "  RX Path: " << stream.rx_path << std::endl;
    std::cout << "  TX Path: " << stream.tx_path << std::endl;

    // Keep server running
    std::cout << "\nRTMP Server is running. Press Ctrl+C to stop..." << std::endl;
    while (server.is_running()) {
        sleep(1);
    }

    return 0;
}
