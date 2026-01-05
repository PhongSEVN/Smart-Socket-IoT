import 'package:flutter/material.dart';
import 'room_management_screen.dart';
import 'add_member_screen.dart';
import 'member_detail_screen.dart';

class HomeDetailScreen extends StatefulWidget {
  final String homeName;
  const HomeDetailScreen({super.key, required this.homeName});

  @override
  State<HomeDetailScreen> createState() => _HomeDetailScreenState();
}

class _HomeDetailScreenState extends State<HomeDetailScreen> {
  late String _currentHomeName;
  
  