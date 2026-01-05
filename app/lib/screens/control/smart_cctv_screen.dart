import 'package:flutter/material.dart';

class SmartCCTVScreen extends StatefulWidget {
  final Map<String, dynamic> device;
  const SmartCCTVScreen({super.key, required this.device});

  @override
  State<SmartCCTVScreen> createState() => _SmartCCTVScreenState();
}

class _SmartCCTVScreenState extends State<SmartCCTVScreen> {
  bool _isOn = true;
  bool _isRecording = false;
  bool _isMuted = false;
  bool _privateMode = false;
  bool _nightMode = false;
  bool _isPlaying = true;

  @override
  void initState() {
    super.initState();
    _isOn = widget.device['isOn'] ?? true;
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.white,
      appBar: AppBar(
        title: const Text("Control Device", style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold)),
        centerTitle: true,
        backgroundColor: Colors.white,
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
        actions: [
          IconButton(
            icon: const Icon(Icons.more_vert, color: Colors.black),
            onPressed: () {},
          ),
        ],
      ),
      body: SafeArea(
        child: SingleChildScrollView(
        child: Column(
          children: [
            