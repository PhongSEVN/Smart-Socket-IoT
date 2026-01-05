import 'package:flutter/material.dart';

class DeviceConnectionScreen extends StatefulWidget {
  final String deviceName;
  final IconData deviceIcon;
  final String imagePath;

  const DeviceConnectionScreen({
    super.key,
    required this.deviceName,
    required this.deviceIcon,
    this.imagePath = 'assets/camera.png',
  });

  @override
  State<DeviceConnectionScreen> createState() => _DeviceConnectionScreenState();
}

class _DeviceConnectionScreenState extends State<DeviceConnectionScreen>
    with TickerProviderStateMixin {
  int status = 1; 