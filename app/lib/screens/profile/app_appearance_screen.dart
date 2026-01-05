import 'dart:ui';
import 'package:flutter/material.dart';
import 'app_language_screen.dart';

class AppAppearanceScreen extends StatefulWidget {
  const AppAppearanceScreen({super.key});

  @override
  State<AppAppearanceScreen> createState() => _AppAppearanceScreenState();
}

class _AppAppearanceScreenState extends State<AppAppearanceScreen> {
  String _currentTheme = "Light";
  String _currentLanguage = "English (US)";

  void _showThemeDialog() {
    showGeneralDialog(
      context: context,
      barrierDismissible: true,
      barrierLabel: "Dismiss",
      barrierColor: Colors.black.withOpacity(0.5),
      transitionDuration: const Duration(milliseconds: 200),
      pageBuilder: (context, animation, secondaryAnimation) {
        String tempTheme = _currentTheme;
        return Scaffold(
          backgroundColor: Colors.transparent,
          body: Stack(
            children: [
              