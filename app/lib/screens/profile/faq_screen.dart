import 'package:flutter/material.dart';

class FAQScreen extends StatefulWidget {
  const FAQScreen({super.key});

  @override
  State<FAQScreen> createState() => _FAQScreenState();
}

class _FAQScreenState extends State<FAQScreen> {
  String selectedCategory = "General";
  final categories = ["General", "Account", "Services", "Home", "Devices"];

  final Map<String, List<Map<String, String>>> faqData = {
    "General": [
      {
        "q": "What is Smartify?",
        "a": "Smartify is a user-friendly smart home application that enables seamless control and automation of connected devices, enhancing your living experience through innovative technology."
      },
      {
        "q": "How do I add a new device?",
        "a": "Navigate to the Home screen, tap the '+' icon in the top right corner, and follow the on-screen instructions to pair your new device."
      },
      {
        "q": "Can I use Smartify offline?",
        "a": "Some basic local controls may work via Bluetooth or local Wi-Fi, but most remote features and automations require an active internet connection."
      }
    ],
    "Account": [
       {
        "q": "How can I reset my password?",
        "a": "Go to the login screen, tap 'Forgot Password', and follow the instructions sent to your email."
      },
       {
        "q": "How do I update my profile?",
        "a": "Go to the Profile tab and tap on your user information card to edit your details."
      }
    ],
    