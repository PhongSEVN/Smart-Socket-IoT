import 'package:flutter/material.dart';
import 'package:country_picker/country_picker.dart';
import 'setup_widgets.dart';
import 'home_screen.dart';

class SelectCountryScreen extends StatefulWidget {
  const SelectCountryScreen({super.key});

  @override
  State<SelectCountryScreen> createState() => _SelectCountryScreenState();
}

class _SelectCountryScreenState extends State<SelectCountryScreen> {
  late List<Country> _allCountries;
  List<Country> _filteredCountries = [];
  Country? _selectedCountry;
  final TextEditingController _searchController = TextEditingController();

  @override
  void initState() {
    super.initState();
    