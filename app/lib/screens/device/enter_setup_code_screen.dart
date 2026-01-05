import 'package:flutter/material.dart';
import '../../services/auth_service.dart';
import 'device_detected_screen.dart';

class EnterSetupCodeScreen extends StatefulWidget {
  const EnterSetupCodeScreen({super.key});

  @override
  State<EnterSetupCodeScreen> createState() => _EnterSetupCodeScreenState();
}

class _EnterSetupCodeScreenState extends State<EnterSetupCodeScreen> {
  final TextEditingController _codeController = TextEditingController();
  bool _isProcessing = false;

  void _onContinue() async {
    