import 'package:flutter/material.dart';
import 'scene_configuration_screen.dart';

class SunriseSunsetSelectionScreen extends StatefulWidget {
  const SunriseSunsetSelectionScreen({super.key});

  @override
  State<SunriseSunsetSelectionScreen> createState() => _SunriseSunsetSelectionScreenState();
}

class _SunriseSunsetSelectionScreenState extends State<SunriseSunsetSelectionScreen> {
  String selectedOption = "Sunset";
  final options = ["Sunset", "Sunrise"];

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(0xFFF4F6F9),
      appBar: AppBar(
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
        title: const Text("Sunrise / Sunset", style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold)),
        centerTitle: true,
        backgroundColor: const Color(0xFFF4F6F9),
        elevation: 0,
      ),
      body: Column(
        children: [
          Expanded(
            child: SingleChildScrollView(
              padding: const EdgeInsets.all(16),
              child: Container(
                padding: const EdgeInsets.all(16),
                decoration: BoxDecoration(color: Colors.white, borderRadius: BorderRadius.circular(16)),
                child: Column(
                  children: [
                    