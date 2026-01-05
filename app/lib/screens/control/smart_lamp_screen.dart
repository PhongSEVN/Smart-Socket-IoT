import 'package:flutter/material.dart';
import 'dart:math' as math;

class SmartLampScreen extends StatefulWidget {
  final Map<String, dynamic> device;
  const SmartLampScreen({super.key, required this.device});

  @override
  State<SmartLampScreen> createState() => _SmartLampScreenState();
}

class _SmartLampScreenState extends State<SmartLampScreen> with SingleTickerProviderStateMixin {
  bool _isOn = true;
  int _selectedTab = 0; 