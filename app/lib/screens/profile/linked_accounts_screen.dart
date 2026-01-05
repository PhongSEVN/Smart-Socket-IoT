import 'package:flutter/material.dart';

class LinkedAccountsScreen extends StatelessWidget {
  const LinkedAccountsScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.white,
      appBar: AppBar(
        title: const Text("Linked Accounts", style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold)),
        centerTitle: true,
        backgroundColor: Colors.white,
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
      ),
      body: Padding(
        padding: const EdgeInsets.symmetric(horizontal: 24, vertical: 10),
        child: Column(
          children: [
            _buildAccountTile(
              context,
              name: "Google",
              iconAsset: "assets/images/google_logo.png",
              isConnected: true,
            ),
            const SizedBox(height: 16),
            _buildAccountTile(
              context,
              name: "Apple",
              iconAsset: "assets/images/apple_logo.png",
              isConnected: true,
              isIconDark: true, 
            ),
            const SizedBox(height: 16),
            _buildAccountTile(
              context,
              name: "Facebook",
              iconData: Icons.facebook,
              iconColor: const Color(0xFF1877F2),
              isConnected: false,
            ),
            const SizedBox(height: 16),
             _buildAccountTile(
              context,
              name: "Twitter",
              