import 'package:flutter/material.dart';
import 'searching_screen.dart';
import 'home_screen.dart';
void main() {
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return const MaterialApp(
      debugShowCheckedModeBanner: false,
      home: CCTVSetupScreen(),
    );
  }
}

class CCTVSetupScreen extends StatefulWidget {
  const CCTVSetupScreen({super.key});

  @override
  State<CCTVSetupScreen> createState() => _CCTVSetupScreenState();
}

class _CCTVSetupScreenState extends State<CCTVSetupScreen>
    with TickerProviderStateMixin {
  int step = 1;
  late AnimationController _progressController;

  @override
  void initState() {
    super.initState();
    _progressController =
        AnimationController(vsync: this, duration: const Duration(seconds: 4))
          ..addListener(() {
            setState(() {});
            if (_progressController.isCompleted) {
              setState(() => step = 3);
            }
          });
  }

  @override
  void dispose() {
    _progressController.dispose();
    super.dispose();
  }

  void startConnecting() {
    setState(() => step = 2);
    _progressController.forward(from: 0);
  }

  