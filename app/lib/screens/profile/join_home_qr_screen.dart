import 'package:flutter/material.dart';
import 'package:mobile_scanner/mobile_scanner.dart';
import 'join_home_code_screen.dart';

class JoinHomeQRScreen extends StatefulWidget {
  const JoinHomeQRScreen({super.key});

  @override
  State<JoinHomeQRScreen> createState() => _JoinHomeQRScreenState();
}

class _JoinHomeQRScreenState extends State<JoinHomeQRScreen> {
  final MobileScannerController _controller = MobileScannerController();
  bool _isScanned = false; 