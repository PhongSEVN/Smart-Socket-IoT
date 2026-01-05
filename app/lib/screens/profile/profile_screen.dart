import 'dart:ui' as ui;
import 'package:flutter/material.dart';
import '../../services/auth_service.dart';
import '../auth/welcome_screen.dart';
import 'help_support_screen.dart';
import 'app_appearance_screen.dart';
import 'notifications_screen.dart';
import 'account_security_screen.dart';
import 'linked_accounts_screen.dart';
import 'additional_settings_screen.dart';
import 'additional_settings_screen.dart';
import 'data_analytics_screen.dart';
import 'my_profile_screen.dart';
import 'voice_assistants_screen.dart';
import 'home_management_screen.dart';

class ProfileScreen extends StatefulWidget {
  const ProfileScreen({super.key});

  @override
  State<ProfileScreen> createState() => _ProfileScreenState();
}

class _ProfileScreenState extends State<ProfileScreen> {
  String _userName = "User";
  String _userEmail = "user@example.com";
  String? _avatarUrl;

  @override
  void initState() {
    super.initState();
    _loadUserData();
  }

  Future<void> _loadUserData() async {
    final userData = await AuthService.getUser();
    if (userData != null && mounted) {
      setState(() {
        _userName = userData['fullName'] ?? "User";
        _userEmail = userData['email'] ?? "user@example.com";
        _avatarUrl = userData['avatarUrl'];
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final isDark = theme.brightness == Brightness.dark;

    return SingleChildScrollView(
      padding: const EdgeInsets.symmetric(horizontal: 24, vertical: 10),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          