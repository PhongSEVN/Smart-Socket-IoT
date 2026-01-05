import 'package:flutter/material.dart';

class SmartRouterScreen extends StatefulWidget {
  final Map<String, dynamic> device;
  const SmartRouterScreen({super.key, required this.device});

  @override
  State<SmartRouterScreen> createState() => _SmartRouterScreenState();
}

class _SmartRouterScreenState extends State<SmartRouterScreen> {
  bool _isOn = true;
  String _networkSpeed = "120 Mbps";
  int _connectedDevices = 5;

  IconData getSafeIcon(dynamic iconVal) {
    if (iconVal is IconData) return iconVal;
    if (iconVal is int) return IconData(iconVal, fontFamily: 'MaterialIcons');
    return Icons.router;
  }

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
          padding: const EdgeInsets.all(24.0),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              