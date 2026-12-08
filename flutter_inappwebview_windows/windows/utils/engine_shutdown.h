#ifndef FLUTTER_INAPPWEBVIEW_PLUGIN_ENGINE_SHUTDOWN_H_
#define FLUTTER_INAPPWEBVIEW_PLUGIN_ENGINE_SHUTDOWN_H_

#include <atomic>

namespace flutter_inappwebview_plugin
{
  // Set as the first step of ~FlutterInappwebviewWindowsPlugin, which runs when
  // the plugin registrar is destroyed during engine shutdown. By then
  // ~FlutterWindowsEngine has already set the messenger's engine to null, so
  // SetMethodCallHandler(nullptr) / SetStreamHandler(nullptr) from a destructor
  // would read through that null engine (FlutterDesktopMessengerSetCallback)
  // and crash. While this flag is set, those unregister calls are skipped: the
  // engine has dropped its message dispatcher, so no message can reach a freed
  // handler anyway.
  inline std::atomic<bool> g_engine_shutting_down{ false };

  inline bool IsEngineShuttingDown()
  {
    return g_engine_shutting_down.load();
  }
}

#endif  // FLUTTER_INAPPWEBVIEW_PLUGIN_ENGINE_SHUTDOWN_H_