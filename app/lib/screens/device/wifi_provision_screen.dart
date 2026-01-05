import 'dart:async';
import 'dart:convert';
import 'dart:io';
import 'package:flutter/material.dart';
import 'package:flutter_blue_plus/flutter_blue_plus.dart';
import 'package:wifi_scan/wifi_scan.dart';
import 'package:permission_handler/permission_handler.dart';
import '../../services/auth_service.dart';
import '../home/home_screen.dart';

class WiFiProvisionScreen extends StatefulWidget {
  final Map<String, dynamic> qrData;

  const WiFiProvisionScreen({super.key, required this.qrData});

  @override
  State<WiFiProvisionScreen> createState() => _WiFiProvisionScreenState();
}

enum ProvisionStage { input, connecting, provisioning, waiting, success, error }

class _WiFiProvisionScreenState extends State<WiFiProvisionScreen> {
  final _ssidController = TextEditingController();
  final _passwordController = TextEditingController();
  bool _obscurePassword = true;
  
  ProvisionStage _stage = ProvisionStage.input;
  String _statusMessage = '';
  int _progress = 0;
  
  BluetoothDevice? _device;
  