import 'dart:async';
import 'dart:convert';
import 'package:flutter/material.dart';
import 'package:web_socket_channel/web_socket_channel.dart';
import 'package:http/http.dart' as http;
import '../../config/constants.dart';
import '../../services/auth_service.dart';

class SmartSocketScreen extends StatefulWidget {
  final Map<String, dynamic> device;
  const SmartSocketScreen({super.key, required this.device});

  @override
  State<SmartSocketScreen> createState() => _SmartSocketScreenState();
}

class _SmartSocketScreenState extends State<SmartSocketScreen> {
  bool _isOn = false;
  double _power = 0.0;
  
  