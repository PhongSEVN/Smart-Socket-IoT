import 'package:flutter/material.dart';
import 'scene_configuration_screen.dart';

class HumiditySelectionScreen extends StatefulWidget {
  const HumiditySelectionScreen({super.key});

  @override
  State<HumiditySelectionScreen> createState() => _HumiditySelectionScreenState();
}

class _HumiditySelectionScreenState extends State<HumiditySelectionScreen> {
  String selectedOption = "Comfortable";
  final options = ["Dry", "Comfortable", "Moist"];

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
          "Humidity",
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
                    