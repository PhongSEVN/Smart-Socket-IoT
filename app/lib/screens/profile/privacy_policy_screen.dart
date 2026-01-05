import 'package:flutter/material.dart';

class PrivacyPolicyScreen extends StatelessWidget {
  const PrivacyPolicyScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.white,
      appBar: AppBar(
        title: const Text("Privacy Policy", style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold)),
        centerTitle: true,
        backgroundColor: Colors.white,
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
      ),
      body: SingleChildScrollView(
        padding: const EdgeInsets.all(24.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: const [
            Text(
              "Last Updated: December 19, 2024",
              style: TextStyle(fontWeight: FontWeight.bold, fontSize: 16),
            ),
            SizedBox(height: 16),
            Text(
              "This Privacy Policy outlines how Smartify (\"we,\" \"us,\" or \"our\") collects, uses, and protects your personal information when you use our smart home application. By using Smartify, you agree to the terms outlined in this policy.",
              style: TextStyle(fontSize: 14, height: 1.5, color: Colors.black87),
            ),
            SizedBox(height: 24),
            Text(
              "1. Information We Collect",
              style: TextStyle(fontSize: 18, fontWeight: FontWeight.bold),
            ),
            SizedBox(height: 12),
            Text(
              "We may collect the following types of information:",
              style: TextStyle(fontSize: 14, height: 1.5, color: Colors.black87),
            ),
            SizedBox(height: 8),
            Text(
              "• Personal Information: This includes but is not limited to your name, email address, and other contact details provided during account creation.\n\n"
              "• Device Information: We collect data related to your connected smart devices, such as device names and statuses.\n\n"
              "• Usage Data: Information about how you interact with the Smartify application, including device control history and app usage patterns.",
              style: TextStyle(fontSize: 14, height: 1.5, color: Colors.black87),
            ),
             SizedBox(height: 24),
            Text(
              "2. How We Use Your Information",
              style: TextStyle(fontSize: 18, fontWeight: FontWeight.bold),
            ),
            SizedBox(height: 12),
            Text(
              "We use the collected information to:\n"
              "• Provide and improve our services.\n"
              "• Personalize your experience.",
              style: TextStyle(fontSize: 14, height: 1.5, color: Colors.black87),
            ),
          ],
        ),
      ),
    );
  }
}
