import 'package:flutter/material.dart';
import 'package:flutter/cupertino.dart';

class SensorCard extends StatelessWidget {
  final String title;
  final String status;
  final IconData icon;
  final bool isOn;
  final ValueChanged<bool> onChanged;

  const SensorCard({
    super.key,
    required this.title,
    required this.status,
    required this.icon,
    required this.isOn,
    required this.onChanged,
  });

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final isDark = theme.brightness == Brightness.dark;
    
    