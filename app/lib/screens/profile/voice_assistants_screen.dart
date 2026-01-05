import 'package:flutter/material.dart';

class VoiceAssistantsScreen extends StatelessWidget {
  const VoiceAssistantsScreen({super.key});

  @override
  Widget build(BuildContext context) {
    final List<Map<String, dynamic>> assistants = [
      {
        'name': 'Google Assistant',
        'icon': 'assets/images/google_logo.png', 