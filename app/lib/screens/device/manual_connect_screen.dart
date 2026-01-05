import 'dart:async';
import 'package:flutter/material.dart';
import '../../services/auth_service.dart';
import '../home/home_screen.dart';
import '../control/smart_lamp_screen.dart';
import '../control/smart_cctv_screen.dart';
import '../control/smart_speaker_screen.dart';
import '../control/smart_ac_screen.dart';

class ManualConnectScreen extends StatefulWidget {
  final String deviceName;
  final String deviceImage;

  const ManualConnectScreen({
    super.key, 
    this.deviceName = "Smart Lamp",
    this.deviceImage = "",
  });

  @override
  State<ManualConnectScreen> createState() => _ManualConnectScreenState();
}

enum ConnectionStage { initial, connecting, connected }

class _ManualConnectScreenState extends State<ManualConnectScreen> {
  ConnectionStage _stage = ConnectionStage.initial;
  int _progress = 0;
  Timer? _progressTimer;
  
  List<Map<String, dynamic>> _rooms = [];
  int? _selectedRoomId;
  bool _loadingRooms = true;

  @override
  void initState() {
    super.initState();
    _loadRooms();
  }

  Future<void> _loadRooms() async {
    final rooms = await AuthService.getRooms();
    if (mounted) {
      setState(() {
        _rooms = rooms;
        _loadingRooms = false;
        