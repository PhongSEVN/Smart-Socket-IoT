import 'package:flutter/material.dart';
import 'scene_configuration_screen.dart';

class WindSpeedSelectionScreen extends StatefulWidget {
  const WindSpeedSelectionScreen({super.key});

  @override
  State<WindSpeedSelectionScreen> createState() => _WindSpeedSelectionScreenState();
}

class _WindSpeedSelectionScreenState extends State<WindSpeedSelectionScreen> {
  String selectedComparator = ">";
  double windSpeed = 45;

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(0xFFF4F6F9),
      appBar: AppBar(
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
        title: const Text("Wind Speed", style: TextStyle(color: Colors.black, fontWeight: FontWeight.bold)),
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
                    