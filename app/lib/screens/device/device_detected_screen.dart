import 'dart:async';
import 'package:flutter/material.dart';
import '../home/home_screen.dart';
import '../control/smart_speaker_screen.dart';

class DeviceDetectedScreen extends StatefulWidget {
  const DeviceDetectedScreen({super.key});

  @override
  State<DeviceDetectedScreen> createState() => _DeviceDetectedScreenState();
}

enum ConnectionStage { initial, connecting, connected }

class _DeviceDetectedScreenState extends State<DeviceDetectedScreen> {
  ConnectionStage _stage = ConnectionStage.initial;
  int _progress = 0;
  Timer? _progressTimer;

  @override
  void dispose() {
    _progressTimer?.cancel();
    super.dispose();
  }

  void _startConnection() {
    setState(() {
      _stage = ConnectionStage.connecting;
      _progress = 0;
    });

    _progressTimer = Timer.periodic(const Duration(milliseconds: 50), (timer) {
      if (mounted) {
        setState(() {
          if (_progress < 100) {
            _progress += 2;
          } else {
            _progressTimer?.cancel();
            _stage = ConnectionStage.connected;
          }
        });
      }
    });
  }

  @override
  Widget build(BuildContext context) {
    if (_stage == ConnectionStage.connected) {
      return _buildConnectedState();
    }

    return Scaffold(
      backgroundColor: Colors.white,
      appBar: AppBar(
        backgroundColor: Colors.white,
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
        title: const Text(
          "Device Detected",
          style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold),
        ),
        centerTitle: true,
        actions: [
          IconButton(
            icon: const Icon(Icons.more_vert, color: Colors.black),
            onPressed: () {},
          ),
        ],
      ),
      body: SafeArea(
        child: Column(
          children: [
            const SizedBox(height: 20),
            const Text(
              "Connect to device",
              style: TextStyle(fontSize: 22, fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 16),
            