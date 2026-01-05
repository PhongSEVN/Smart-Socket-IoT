import 'package:flutter/material.dart';

class DeviceReportScreen extends StatelessWidget {
  final String deviceName;
  final int count;
  final String imagePath;

  const DeviceReportScreen({
    super.key,
    required this.deviceName,
    required this.count,
    required this.imagePath,
  });

  @override
  Widget build(BuildContext context) {
    