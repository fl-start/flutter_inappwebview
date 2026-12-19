#include <flutter/encodable_value.h>
#include <gtest/gtest.h>

#include <memory>
#include <optional>
#include <string>

#include "in_app_webview/webview_channel_delegate.h"

namespace flutter_inappwebview_plugin {
namespace test {

// A null Dart reply (JS called a handler name that is not registered) reaches
// the callback as Success() with a null pointer. It must arrive as nullopt,
// never as an optional holding nullptr (that crashed in onCallJsHandler).
TEST(CallJsHandlerCallback, NullReplyDecodesToNullopt) {
  auto callback = std::make_unique<WebViewChannelDelegate::CallJsHandlerCallback>();
  bool called = false;
  bool hadValue = true;
  callback->defaultBehaviour =
      [&](const std::optional<const flutter::EncodableValue*> response) {
        called = true;
        hadValue = response.has_value();
      };
  callback->Success();
  EXPECT_TRUE(called);
  EXPECT_FALSE(hadValue);
}

TEST(CallJsHandlerCallback, StringReplyIsPassedThrough) {
  auto callback = std::make_unique<WebViewChannelDelegate::CallJsHandlerCallback>();
  std::string json;
  callback->defaultBehaviour =
      [&](const std::optional<const flutter::EncodableValue*> response) {
        ASSERT_TRUE(response.has_value());
        ASSERT_NE(response.value(), nullptr);
        json = std::get<std::string>(*response.value());
      };
  callback->Success(flutter::EncodableValue(std::string("{\"a\":1}")));
  EXPECT_EQ(json, "{\"a\":1}");
}

}  // namespace test
}  // namespace flutter_inappwebview_plugin
