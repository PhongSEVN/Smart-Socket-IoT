import 'package:flutter/material.dart';
import 'dart:math' as math;

class SmartACScreen extends StatefulWidget {
  final Map<String, dynamic> device;
  const SmartACScreen({super.key, required this.device});

  @override
  State<SmartACScreen> createState() => _SmartACScreenState();
}

class _SmartACScreenState extends State<SmartACScreen> {
  bool _isOn = true;
  int _selectedTab = 0; 