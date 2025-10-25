# RTMP Module Documentation

## Overview
Module RTMP cung cấp các tính năng để quản lý RTMP server và các luồng stream.

## API Reference

### RTMPServer Class

#### Constructor
```cpp
RTMPServer();
```
Khởi tạo RTMP server instance.

#### Destructor
```cpp
~RTMPServer();
```
Tự động dừng server nếu nó đang chạy.

### Server Management

#### start(uint16_t port = 1935)
```cpp
bool start(uint16_t port = 1935);
```
- **Mô tả:** Khởi động RTMP server trên port được chỉ định
- **Tham số:**
  - `port`: Port để chạy server (mặc định 1935)
- **Trả về:** `true` nếu thành công, `false` nếu server đã running

#### stop()
```cpp
void stop();
```
- **Mô tả:** Dừng RTMP server và xóa tất cả streams

#### is_running()
```cpp
bool is_running() const;
```
- **Mô tả:** Kiểm tra trạng thái server
- **Trả về:** `true` nếu server đang chạy, `false` ngược lại

### Stream Management

#### create_stream(const std::string& uuid)
```cpp
StreamInfo create_stream(const std::string& uuid);
```
- **Mô tả:** Tạo một luồng stream mới
- **Tham số:**
  - `uuid`: UUID để xác định stream
- **Trả về:** `StreamInfo` struct chứa thông tin stream
- **Ví dụ:**
  ```cpp
  std::string uuid = "2f0ac1fd-7094-4bef-b0fb-3c106f60db37";
  StreamInfo info = server.create_stream(uuid);
  // info.rx_path = "/stream/2f0ac1fd-7094-4bef-b0fb-3c106f60db37/rx"
  // info.tx_path = "/stream/2f0ac1fd-7094-4bef-b0fb-3c106f60db37/tx"
  ```

#### get_stream(const std::string& uuid)
```cpp
StreamInfo get_stream(const std::string& uuid) const;
```
- **Mô tả:** Lấy thông tin stream từ UUID
- **Tham số:**
  - `uuid`: UUID của stream
- **Trả về:** `StreamInfo` struct, hoặc struct rỗng nếu không tìm thấy

#### delete_stream(const std::string& uuid)
```cpp
bool delete_stream(const std::string& uuid);
```
- **Mô tả:** Xóa một luồng stream
- **Tham số:**
  - `uuid`: UUID của stream cần xóa
- **Trả về:** `true` nếu xóa thành công, `false` nếu stream không tồn tại

### Utility Functions

#### generate_uuid()
```cpp
static std::string generate_uuid();
```
- **Mô tả:** Tạo UUID ngẫu nhiên
- **Trả về:** Chuỗi UUID dạng: `xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx`
- **Ví dụ:**
  ```cpp
  std::string uuid = RTMPServer::generate_uuid();
  // uuid = "2f0ac1fd-7094-4bef-b0fb-3c106f60db37"
  ```

## StreamInfo Structure

```cpp
struct StreamInfo {
    std::string uuid;      // UUID của stream
    std::string rx_path;   // Đường dẫn nhận (push): /stream/{uuid}/rx
    std::string tx_path;   // Đường dẫn truyền (view): /stream/{uuid}/tx
};
```

## Usage Example

```cpp
#include "rtmp/rtmp_server.h"
#include <iostream>

int main() {
    // Tạo server instance
    rtmp::RTMPServer server;
    
    // Start server
    if (!server.start(1935)) {
        std::cerr << "Failed to start server" << std::endl;
        return 1;
    }
    
    // Generate UUID
    std::string uuid = rtmp::RTMPServer::generate_uuid();
    std::cout << "Generated UUID: " << uuid << std::endl;
    
    // Create stream
    rtmp::StreamInfo stream = server.create_stream(uuid);
    std::cout << "RX Path: " << stream.rx_path << std::endl;  // /stream/{uuid}/rx
    std::cout << "TX Path: " << stream.tx_path << std::endl;  // /stream/{uuid}/tx
    
    // Get stream info
    rtmp::StreamInfo info = server.get_stream(uuid);
    if (!info.uuid.empty()) {
        std::cout << "Stream found: " << info.uuid << std::endl;
    }
    
    // Delete stream
    if (server.delete_stream(uuid)) {
        std::cout << "Stream deleted successfully" << std::endl;
    }
    
    // Stop server
    server.stop();
    
    return 0;
}
```

## Integration with gRPC

Module này được thiết kế để tích hợp với gRPC. Các hàm sẽ được expose qua gRPC services để cho phép remote calls:

```protobuf
service RTMPService {
    rpc CreateStream(CreateStreamRequest) returns (StreamResponse);
    rpc GetStream(GetStreamRequest) returns (StreamResponse);
    rpc DeleteStream(DeleteStreamRequest) returns (DeleteResponse);
    rpc StartServer(ServerRequest) returns (ServerResponse);
    rpc StopServer(Empty) returns (ServerResponse);
}
```

## Notes

- Stream chỉ có thể được tạo khi server đang chạy
- Khi server dừng, tất cả streams sẽ bị xóa
- UUID nên là unique để tránh conflicts
- Hỗ trợ graceful shutdown thông qua signal handlers
