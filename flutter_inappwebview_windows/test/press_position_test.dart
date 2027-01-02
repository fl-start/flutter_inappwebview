import 'package:flutter/gestures.dart';
import 'package:flutter/services.dart';
import 'package:flutter/widgets.dart';
import 'package:flutter_inappwebview_windows/src/in_app_webview/custom_platform_view.dart';
import 'package:flutter_test/flutter_test.dart';

void main() {
  testWidgets('a mouse press lands where it happened, without a hover before', (
    tester,
  ) async {
    final calls = <MethodCall>[];
    final messenger = tester.binding.defaultBinaryMessenger;
    void mock(String name, Future<Object?> Function(MethodCall) handler) =>
        messenger.setMockMethodCallHandler(MethodChannel(name), handler);
    mock('com.pichillilorenzo/flutter_inappwebview_manager', (c) async => 1);
    mock(
      'com.pichillilorenzo/custom_platform_view_1_events',
      (c) async => null,
    );
    mock('com.pichillilorenzo/custom_platform_view_1', (c) async {
      calls.add(c);
      return null;
    });

    await tester.pumpWidget(
      Directionality(
        textDirection: TextDirection.ltr,
        child: CustomPlatformView(),
      ),
    );
    await tester.pumpAndSettle();

    for (final position in const [Offset(700, 20), Offset(30, 40)]) {
      calls.clear();
      final press = await tester.startGesture(
        position,
        kind: PointerDeviceKind.mouse,
      );
      await press.up();

      final input = calls
          .where(
            (c) =>
                const ['setCursorPos', 'setPointerButton'].contains(c.method),
          )
          .toList();
      final down = input.indexWhere(
        (c) =>
            c.method == 'setPointerButton' &&
            (c.arguments as Map)['kind'] ==
                InAppWebViewPointerEventKind.down.index,
      );
      expect(down, greaterThan(0));
      expect(input[down - 1].method, 'setCursorPos');
      expect(input[down - 1].arguments, [position.dx, position.dy]);
    }
  });
}
