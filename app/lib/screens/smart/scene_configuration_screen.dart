import 'package:flutter/material.dart';

class SceneConfigurationScreen extends StatelessWidget {
  final String conditionTitle;
  final String conditionSubtitle;
  final IconData conditionIcon;
  final Color conditionColor;

  const SceneConfigurationScreen({
    super.key,
    required this.conditionTitle,
    required this.conditionSubtitle,
    required this.conditionIcon,
    required this.conditionColor,
  });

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
        actions: [
          IconButton(onPressed: () {}, icon: const Icon(Icons.more_vert, color: Colors.black)),
        ],
        centerTitle: true,
        title: const Text(
          "Create Scene",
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
              child: Column(
                children: [
                  