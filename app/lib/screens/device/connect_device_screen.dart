import 'dart:async';
import 'package:flutter/material.dart';
import '../../services/auth_service.dart';
import '../home/home_screen.dart';
import 'scan_device_screen.dart';
import '../control/smart_cctv_screen.dart';

class ConnectDeviceScreen extends StatefulWidget {
  const ConnectDeviceScreen({super.key});

  @override
  State<ConnectDeviceScreen> createState() => _ConnectDeviceScreenState();
}

enum ConnectionStage { initial, connecting, connected }

class _ConnectDeviceScreenState extends State<ConnectDeviceScreen> {
  ConnectionStage _stage = ConnectionStage.initial;
  int _progress = 0;
  Timer? _progressTimer;
  bool _isConnecting = false; 