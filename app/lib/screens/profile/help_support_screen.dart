import 'package:flutter/material.dart';
import 'faq_screen.dart';
import 'contact_support_screen.dart';
import 'privacy_policy_screen.dart';
import 'terms_of_service_screen.dart';

class HelpSupportScreen extends StatelessWidget {
  const HelpSupportScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.white,
      appBar: AppBar(
        title: const Text("Help & Support", style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold)),
        centerTitle: true,
        backgroundColor: Colors.white,
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
      ),
      body: SingleChildScrollView(
        padding: const EdgeInsets.symmetric(vertical: 10),
        child: Column(
          children: [
            _buildMenuItem(context, "FAQ", () => Navigator.push(context, MaterialPageRoute(builder: (_) => const FAQScreen()))),
            _buildMenuItem(context, "Contact Support", () => Navigator.push(context, MaterialPageRoute(builder: (_) => const ContactSupportScreen()))),
            _buildMenuItem(context, "Privacy Policy", () => Navigator.push(context, MaterialPageRoute(builder: (_) => const PrivacyPolicyScreen()))),
            _buildMenuItem(context, "Terms of Service", () => Navigator.push(context, MaterialPageRoute(builder: (_) => const TermsOfServiceScreen()))),
            _buildMenuItem(context, "Partner", () {}),
            _buildMenuItem(context, "Job Vacancy", () {}),
            _buildMenuItem(context, "Accessibility", () {}),
            _buildMenuItem(context, "Feedback", () {}),
            _buildMenuItem(context, "About us", () {}),
            _buildMenuItem(context, "Rate us", () {}),
            _buildMenuItem(context, "Visit Our Website", () {}),
            _buildMenuItem(context, "Follow us on Social Media", () {}),
          ],
        ),
      ),
    );
  }

  Widget _buildMenuItem(BuildContext context, String title, VoidCallback onTap) {
    return ListTile(
      title: Text(
        title,
        style: const TextStyle(
          fontSize: 16,
          fontWeight: FontWeight.w600,
          color: Colors.black87,
        ),
      ),
      trailing: const Icon(Icons.chevron_right, color: Colors.grey),
      onTap: onTap,
      contentPadding: const EdgeInsets.symmetric(horizontal: 24, vertical: 4),
    );
  }
}
