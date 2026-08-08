package com.example.unitconverter.android

import ExchangeRatesService
import android.content.pm.ActivityInfo
import android.os.Bundle
import android.util.Log
import android.content.res.Configuration
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.border
import androidx.compose.foundation.gestures.Orientation
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.CornerSize
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.ArrowDropDown
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.platform.ClipboardManager
import androidx.compose.ui.platform.LocalClipboardManager
import androidx.compose.ui.text.AnnotatedString
import androidx.compose.ui.text.TextStyle
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.example.unitconverter.android.BuildConfig

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val currentOrientation = resources.configuration.orientation
        setContent {
            MyApplicationTheme {
                MainScreen(currentOrientation)
            }
        }
    }
}

@Composable
fun MainScreen(orientation: Int) {
    val clipboardManager: ClipboardManager = LocalClipboardManager.current
    var inputValue by remember { mutableStateOf("") }
    var selectedCategory by remember { mutableStateOf("Distance") }
    var selectedOptionFrom by remember { mutableStateOf("") }
    var selectedOptionTo by remember { mutableStateOf("") }
    var exchangeRates by remember { mutableStateOf<Map<String, Double>>(emptyMap()) }

    val convertedValue by remember {
        derivedStateOf {
            convertValue(
                input = inputValue,
                category = selectedCategory,
                from = selectedOptionFrom,
                to = selectedOptionTo,
                rates = exchangeRates
            )
        }
    }

    var buttonText by remember { mutableStateOf("Copy") }

    LaunchedEffect(selectedOptionFrom) {
        if (selectedCategory == "Currency" && selectedOptionFrom.isNotEmpty()) {
            val service = ExchangeRatesService()
            val fetchedRates = service.fetchExchangeRates(selectedOptionFrom)
            if (fetchedRates != null) {
                exchangeRates = fetchedRates.rates
                Log.d("ExchangeRates", "Fetched rates: $exchangeRates")
            } else {
                Log.e("ExchangeRates", "Failed to fetch exchange rates.")
            }
            service.closeClient()
        }
    }

    if (orientation == Configuration.ORIENTATION_PORTRAIT) {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(20.dp),
            verticalArrangement = Arrangement.spacedBy(12.dp)
        ) {
            CategorySelector(
                selectedCategory = selectedCategory,
                onCategoryChange = { selectedCategory = it },
                selectedOptionFrom = selectedOptionFrom,
                onOptionFromChange = { selectedOptionFrom = it },
                selectedOptionTo = selectedOptionTo,
                onOptionToChange = { selectedOptionTo = it },
                orientation
            )

            Column {
                Row(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalArrangement = Arrangement.SpaceBetween
                ) {
                    TextField(
                        value = inputValue,
                        onValueChange = {},
                        modifier = Modifier.weight(1f),
                        placeholder = { Text("0", fontSize = 15.sp) },
                        readOnly = true,
                        textStyle = TextStyle(fontSize = 15.sp)
                    )
                    Spacer(modifier = Modifier.width(8.dp))
                    if (BuildConfig.FLAVOR == "paid") {
                        Button(
                            onClick = {
                                clipboardManager.setText(AnnotatedString(inputValue))
                                buttonText = "Copy"
                            }
                        ) {
                            Text(buttonText)
                        }
                    }
                }

                Spacer(modifier = Modifier.height(8.dp))

                if (BuildConfig.FLAVOR == "paid") {
                    Button(
                        onClick = {
                            inputValue = convertedValue
                            val temp = selectedOptionTo
                            selectedOptionTo = selectedOptionFrom
                            selectedOptionFrom = temp
                        }
                    ) {
                        Text(
                            text = "↑↓",
                            style = MaterialTheme.typography.bodyLarge.copy(
                                fontSize = 23.sp
                            ))
                    }
                }

                Spacer(modifier = Modifier.height(8.dp))

                Row(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalArrangement = Arrangement.SpaceBetween
                ) {
                    TextField(
                        value = convertedValue,
                        onValueChange = {},
                        modifier = Modifier.weight(1f),
                        readOnly = true,
                        textStyle = TextStyle(fontSize = 18.sp)
                    )
                    Spacer(modifier = Modifier.width(8.dp))
                    if (BuildConfig.FLAVOR == "paid") {
                        Button(
                            onClick = {
                                clipboardManager.setText(AnnotatedString(convertedValue))
                                buttonText = "Copy"
                            }
                        ) {
                            Text(buttonText)
                        }
                    }
                }
            }

            CalculatorKeyboard(onKeyPress = { key ->
                when (key) {
                    "C" -> inputValue = ""
                    "⌫" -> if (inputValue.isNotEmpty()) inputValue = inputValue.dropLast(1)
                    "." -> if (!inputValue.contains(".")) inputValue += key
                    else -> inputValue += key
                }
            }, orientation)
        }
    }
    else {
        Row(
            modifier = Modifier
                .fillMaxSize()
                .padding(16.dp),
            horizontalArrangement = Arrangement.SpaceBetween
        ) {
            CalculatorKeyboard(onKeyPress = { key ->
                when (key) {
                    "C" -> inputValue = ""
                    "⌫" -> if (inputValue.isNotEmpty()) inputValue = inputValue.dropLast(1)
                    "." -> if (!inputValue.contains(".")) inputValue += key
                    else -> inputValue += key
                }
            }, orientation)

            Spacer(modifier = Modifier.width(8.dp))

            Column {
                Row(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalArrangement = Arrangement.SpaceBetween
                ) {
                    TextField(
                        value = inputValue,
                        onValueChange = {},
                        modifier = Modifier.weight(1f),
                        placeholder = { Text("0", fontSize = 18.sp) },
                        readOnly = true,
                        textStyle = TextStyle(fontSize = 18.sp)
                    )
                    Spacer(modifier = Modifier.width(8.dp))
                    if (BuildConfig.FLAVOR == "paid") {
                        Button(
                            onClick = {
                                clipboardManager.setText(AnnotatedString(inputValue))
                                buttonText = "Copy"
                            }
                        ) {
                            Text(buttonText)
                        }
                    }
                }

                Spacer(modifier = Modifier.height(8.dp))

                if (BuildConfig.FLAVOR == "paid") {
                    Button(
                        onClick = {
                            inputValue = convertedValue
                            val temp = selectedOptionTo
                            selectedOptionTo = selectedOptionFrom
                            selectedOptionFrom = temp
                        }
                    ) {
                        Text(
                            text = "↑↓",
                            style = MaterialTheme.typography.bodyLarge.copy(
                                fontSize = 23.sp
                            ))
                    }
                }

                Spacer(modifier = Modifier.height(4.dp))

                Row(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalArrangement = Arrangement.SpaceBetween
                ) {
                    TextField(
                        value = convertedValue,
                        onValueChange = {},
                        modifier = Modifier.weight(1f),
                        readOnly = true,
                        textStyle = TextStyle(fontSize = 18.sp)
                    )
                    Spacer(modifier = Modifier.width(8.dp))
                    if (BuildConfig.FLAVOR == "paid") {
                        Button(
                            onClick = {
                                clipboardManager.setText(AnnotatedString(convertedValue))
                                buttonText = "Copy"
                            }
                        ) {
                            Text(buttonText)
                        }
                    }
                }

                Spacer(modifier = Modifier.height(16.dp))

                CategorySelector(
                    selectedCategory = selectedCategory,
                    onCategoryChange = { selectedCategory = it },
                    selectedOptionFrom = selectedOptionFrom,
                    onOptionFromChange = { selectedOptionFrom = it },
                    selectedOptionTo = selectedOptionTo,
                    onOptionToChange = { selectedOptionTo = it },
                    orientation
                )
            }
        }
    }
}


@Composable
fun CalculatorKeyboard(onKeyPress: (String) -> Unit, orientation: Int) {
    val buttons = listOf(
        listOf("C" to 2f, "⌫" to 1f),
        listOf("7" to 1f, "8" to 1f, "9" to 1f),
        listOf("4" to 1f, "5" to 1f, "6" to 1f),
        listOf("1" to 1f, "2" to 1f, "3" to 1f),
        listOf("0" to 2f, "." to 1f)
    )

    if (orientation == Configuration.ORIENTATION_PORTRAIT) {
        Column {
            for (row in buttons) {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(0.dp),
                    horizontalArrangement = Arrangement.SpaceEvenly
                ) {
                    for ((button, weight) in row) {
                        Button(
                            onClick = { onKeyPress(button) },
                            modifier = Modifier
                                .weight(weight)
                                .height(55.dp)
                                .clip(MaterialTheme.shapes.small.copy(CornerSize(15.dp)))
                                .border(1.dp, MaterialTheme.colorScheme.onBackground, shape = MaterialTheme.shapes.small.copy(CornerSize(15.dp))),
                            colors = ButtonDefaults.buttonColors(
                                containerColor = MaterialTheme.colorScheme.onBackground,
                                contentColor = MaterialTheme.colorScheme.inversePrimary
                            ),
                            elevation = ButtonDefaults.buttonElevation(0.dp),
                            shape = MaterialTheme.shapes.small.copy(CornerSize(5.dp))
                        ) {
                            Text(
                                text = button,
                                style = MaterialTheme.typography.bodyLarge.copy(
                                    fontSize = 20.sp
                                )
                            )
                        }
                    }
                }
            }
        }
    }
    else {
        Column {
            for (row in buttons) {
                Row(
                    modifier = Modifier
                        .width(300.dp)
                        .padding(0.dp),
                    horizontalArrangement = Arrangement.SpaceEvenly
                ) {
                    for ((button, weight) in row) {
                        Button(
                            onClick = { onKeyPress(button) },
                            modifier = Modifier
                                .weight(weight)
                                .height(55.dp)
                                .clip(MaterialTheme.shapes.small.copy(CornerSize(15.dp)))
                                .border(1.dp, MaterialTheme.colorScheme.onBackground, shape = MaterialTheme.shapes.small.copy(CornerSize(15.dp))),
                            colors = ButtonDefaults.buttonColors(
                                containerColor = MaterialTheme.colorScheme.onBackground,
                                contentColor = MaterialTheme.colorScheme.inversePrimary
                            ),
                            elevation = ButtonDefaults.buttonElevation(0.dp),
                            shape = MaterialTheme.shapes.small.copy(CornerSize(15.dp))
                        ) {
                            Text(
                                text = button,
                                style = MaterialTheme.typography.bodyLarge.copy(
                                    fontSize = 23.sp
                                )
                            )
                        }
                    }
                }
            }
        }
    }
}

@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun CategorySelector(
    selectedCategory: String,
    onCategoryChange: (String) -> Unit,
    selectedOptionFrom: String,
    onOptionFromChange: (String) -> Unit,
    selectedOptionTo: String,
    onOptionToChange: (String) -> Unit,
    orientation: Int
) {
    var isCategoryDropdownExpanded by remember { mutableStateOf(false) }
    var isFromOptionDropdownExpanded by remember { mutableStateOf(false) }
    var isToOptionDropdownExpanded by remember { mutableStateOf(false) }

    val options = when (selectedCategory) {
        "Distance" -> listOf("Kilometers", "Miles", "Meters")
        "Weight" -> listOf("Kilograms", "Pounds", "Ounces")
        "Currency" -> listOf("USD", "EUR", "BYN")
        else -> emptyList()
    }

    if (orientation == Configuration.ORIENTATION_PORTRAIT) {
        Column(modifier = Modifier.padding(16.dp)) {
            ExposedDropdownMenuBox(
                expanded = isCategoryDropdownExpanded,
                onExpandedChange = { isCategoryDropdownExpanded = it }
            ) {
                TextField(
                    value = selectedCategory,
                    onValueChange = {},
                    readOnly = true,
                    modifier = Modifier
                        .fillMaxWidth()
                        .menuAnchor(),
                    trailingIcon = {
                        Icon(
                            Icons.Default.ArrowDropDown,
                            contentDescription = null
                        )
                    }
                )
                DropdownMenu(
                    expanded = isCategoryDropdownExpanded,
                    onDismissRequest = { isCategoryDropdownExpanded = false }
                ) {
                    listOf("Distance", "Weight", "Currency").forEach { category ->
                        DropdownMenuItem(
                            text = { Text(category) },
                            onClick = {
                                onCategoryChange(category)
                                onOptionFromChange("")
                                onOptionToChange("")
                                isCategoryDropdownExpanded = false
                            }
                        )
                    }
                }
            }

            Spacer(modifier = Modifier.height(16.dp))

            ExposedDropdownMenuBox(
                expanded = isFromOptionDropdownExpanded,
                onExpandedChange = { isFromOptionDropdownExpanded = it }
            ) {
                TextField(
                    value = selectedOptionFrom,
                    onValueChange = {},
                    readOnly = true,
                    modifier = Modifier
                        .fillMaxWidth()
                        .menuAnchor(),
                    label = { Text("From") },
                    trailingIcon = {
                        Icon(
                            Icons.Default.ArrowDropDown,
                            contentDescription = null
                        )
                    }
                )
                DropdownMenu(
                    expanded = isFromOptionDropdownExpanded,
                    onDismissRequest = { isFromOptionDropdownExpanded = false }
                ) {
                    options.filter{option -> option != selectedOptionTo}.forEach { option ->
                        DropdownMenuItem(
                            text = { Text(option) },
                            onClick = {
                                onOptionFromChange(option)
                                isFromOptionDropdownExpanded = false
                            }
                        )
                    }
                }
            }

            Spacer(modifier = Modifier.height(16.dp))

            ExposedDropdownMenuBox(
                expanded = isToOptionDropdownExpanded,
                onExpandedChange = { isToOptionDropdownExpanded = it }
            ) {
                TextField(
                    value = selectedOptionTo,
                    onValueChange = {},
                    readOnly = true,
                    modifier = Modifier
                        .fillMaxWidth()
                        .menuAnchor(),
                    label = { Text("To") },
                    trailingIcon = {
                        Icon(
                            Icons.Default.ArrowDropDown,
                            contentDescription = null
                        )
                    }
                )
                DropdownMenu(
                    expanded = isToOptionDropdownExpanded,
                    onDismissRequest = { isToOptionDropdownExpanded = false }
                ) {
                    options.filter{option -> option != selectedOptionFrom}.forEach { option ->
                        DropdownMenuItem(
                            text = { Text(option) },
                            onClick = {
                                onOptionToChange(option)
                                isToOptionDropdownExpanded = false
                            }
                        )
                    }
                }
            }
        }
    }
    else {
        Row {
            ExposedDropdownMenuBox(
                expanded = isCategoryDropdownExpanded,
                onExpandedChange = { isCategoryDropdownExpanded = it }
            ) {
                TextField(
                    value = selectedCategory,
                    onValueChange = {},
                    readOnly = true,
                    modifier = Modifier
                        .width(140.dp)
                        .menuAnchor(),
                    trailingIcon = {
                        Icon(
                            Icons.Default.ArrowDropDown,
                            contentDescription = null
                        )
                    }
                )
                DropdownMenu(
                    expanded = isCategoryDropdownExpanded,
                    onDismissRequest = { isCategoryDropdownExpanded = false }
                ) {
                    listOf("Distance", "Weight", "Currency").forEach { category ->
                        DropdownMenuItem(
                            text = { Text(category) },
                            onClick = {
                                onCategoryChange(category)
                                onOptionFromChange("")
                                onOptionToChange("")
                                isCategoryDropdownExpanded = false
                            }
                        )
                    }
                }
            }

            Spacer(modifier = Modifier.width(8.dp))

            ExposedDropdownMenuBox(
                expanded = isFromOptionDropdownExpanded,
                onExpandedChange = { isFromOptionDropdownExpanded = it }
            ) {
                TextField(
                    value = selectedOptionFrom,
                    onValueChange = {},
                    readOnly = true,
                    modifier = Modifier
                        .width(155.dp)
                        .menuAnchor(),
                    label = { Text("From") },
                    trailingIcon = {
                        Icon(
                            Icons.Default.ArrowDropDown,
                            contentDescription = null
                        )
                    }
                )
                DropdownMenu(
                    expanded = isFromOptionDropdownExpanded,
                    onDismissRequest = { isFromOptionDropdownExpanded = false }
                ) {
                    options.filter{option -> option != selectedOptionTo}.forEach { option ->
                        DropdownMenuItem(
                            text = { Text(option) },
                            onClick = {
                                onOptionFromChange(option)
                                isFromOptionDropdownExpanded = false
                            }
                        )
                    }
                }
            }

            Spacer(modifier = Modifier.width(8.dp))

            ExposedDropdownMenuBox(
                expanded = isToOptionDropdownExpanded,
                onExpandedChange = { isToOptionDropdownExpanded = it }
            ) {
                TextField(
                    value = selectedOptionTo,
                    onValueChange = {},
                    readOnly = true,
                    modifier = Modifier
                        .width(155.dp)
                        .menuAnchor(),
                    label = { Text("To") },
                    trailingIcon = {
                        Icon(
                            Icons.Default.ArrowDropDown,
                            contentDescription = null
                        )
                    }
                )
                DropdownMenu(
                    expanded = isToOptionDropdownExpanded,
                    onDismissRequest = { isToOptionDropdownExpanded = false }
                ) {
                    options.filter{option -> option != selectedOptionFrom}.forEach { option ->
                        DropdownMenuItem(
                            text = { Text(option) },
                            onClick = {
                                onOptionToChange(option)
                                isToOptionDropdownExpanded = false
                            }
                        )
                    }
                }
            }
        }
    }
}

fun convertValue(input: String, category: String, from: String, to: String, rates: Map<String, Double> = emptyMap()): String {
    if (input.isEmpty() || from.isEmpty() || to.isEmpty() || from == to) return input

    val value = input.toDoubleOrNull() ?: return "Invalid input"
    return when (category) {
        "Distance" -> {
            val fromMeters = when (from) {
                "Kilometers" -> value * 1000
                "Miles" -> value * 1609.34
                "Meters" -> value
                else -> return "Error"
            }
            val toMeters = when (to) {
                "Kilometers" -> fromMeters / 1000
                "Miles" -> fromMeters / 1609.34
                "Meters" -> fromMeters
                else -> return "Error"
            }
            "%.2f".format(toMeters)
        }

        "Weight" -> {
            val fromKg = when (from) {
                "Kilograms" -> value
                "Pounds" -> value / 2.20462
                "Ounces" -> value / 35.274
                else -> return "Error"
            }
            val toKg = when (to) {
                "Kilograms" -> fromKg
                "Pounds" -> fromKg * 2.20462
                "Ounces" -> fromKg * 35.274
                else -> return "Error"
            }
            "%.2f".format(toKg)
        }

        "Currency" -> {
            if (rates.isEmpty()) return "Rates not available"
            val fromRate = rates[from] ?: return "Error: Rate for $from not found"
            val toRate = rates[to] ?: return "Error: Rate for $to not found"
            "%.2f".format(value * toRate / fromRate)
        }

        else -> "Unsupported category"
    }
}
