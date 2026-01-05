import 'package:flutter/material.dart';
import 'dart:math' as math;

class SmartSpeakerScreen extends StatefulWidget {
  final Map<String, dynamic> device;
  const SmartSpeakerScreen({super.key, required this.device});

  @override
  State<SmartSpeakerScreen> createState() => _SmartSpeakerScreenState();
}

class _SmartSpeakerScreenState extends State<SmartSpeakerScreen> {
  bool _isOn = true;
  double _volume = 65.0;
  bool _isPlaying = false;
  double _progress = 0.7; 