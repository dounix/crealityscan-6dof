#pragma once

#include <mutex>
#include <string>

namespace creality6dof {

enum class LogLevel {
  Debug = 0,
  Info = 1,
  Warn = 2,
  Error = 3,
};

class Logger {
 public:
  static Logger& Get();

  bool Open(const std::wstring& path, const std::string& level);
  void SetLevel(const std::string& level);
  void Close();

  void Write(LogLevel level, const char* fmt, ...);

 private:
  Logger() = default;
  std::mutex mutex_;
  void* file_ = nullptr;  // FILE*
  LogLevel minLevel_ = LogLevel::Info;
};

}  // namespace creality6dof

#define LOG_DBG(...) \
  ::creality6dof::Logger::Get().Write(::creality6dof::LogLevel::Debug, __VA_ARGS__)
#define LOG_INF(...) \
  ::creality6dof::Logger::Get().Write(::creality6dof::LogLevel::Info, __VA_ARGS__)
#define LOG_WRN(...) \
  ::creality6dof::Logger::Get().Write(::creality6dof::LogLevel::Warn, __VA_ARGS__)
#define LOG_ERR(...) \
  ::creality6dof::Logger::Get().Write(::creality6dof::LogLevel::Error, __VA_ARGS__)
