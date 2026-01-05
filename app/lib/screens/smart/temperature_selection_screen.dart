import 'package:flutter/material.dart';
import 'scene_configuration_screen.dart';

class TemperatureSelectionScreen extends StatefulWidget {
  const TemperatureSelectionScreen({super.key});

  @override
  State<TemperatureSelectionScreen> createState() => _TemperatureSelectionScreenState();
}

class _TemperatureSelectionScreenState extends State<TemperatureSelectionScreen> {
  String selectedComparator = ">";
  double temperature = 20;

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(0xFFF4F6F9),
      appBar: AppBar(
        backgroundColor: const Color(0xFFF4F6F9),
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.black),
          onPressed: () => Navigator.pop(context),
        ),
        centerTitle: true,
        title: const Text(
          "Temperature",
          style: TextStyle(
            color: Colors.black,
            fontSize: 20,
            fontWeight: FontWeight.bold,
          ),
        ),
      ),
      body: Column(
        children: [
          Expanded(
            child: SingleChildScrollView(
              padding: const EdgeInsets.all(16),
              child: Container(
                padding: const EdgeInsets.all(16),
                decoration: BoxDecoration(
                  color: Colors.white,
                  borderRadius: BorderRadius.circular(16),
                ),
                child: Column(
                  children: [
                    