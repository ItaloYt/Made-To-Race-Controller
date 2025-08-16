package game.italo.madetoracecontroller

import android.os.Bundle
import android.util.Log
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.fillMaxHeight
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.TextUnit
import androidx.compose.ui.unit.TextUnitType
import game.italo.madetoracecontroller.ui.theme.MadeToRaceControllerTheme
import kotlinx.coroutines.Runnable

class MainActivity : ComponentActivity() {
    private var closed: Boolean = false;

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        setContent {
            MadeToRaceControllerTheme {
                Connecting()
            }
        }

        Log.i("MainActivity", "Stop creating man!");

        val client: Client = Client()

        val thread: Thread = Thread(Runnable {
            client.init()

            while (!this.closed) {
                client.update()

                Thread.sleep(100)
            }

            client.deinit();
        })

        thread.start()
    }

    override fun onDestroy() {
        super.onDestroy()

        this.closed = true
    }
}

@Composable
fun Connecting() {
    Box(modifier = Modifier.fillMaxWidth().fillMaxHeight().background(color = MaterialTheme.colorScheme.background)) {
        Text(text = "Connecting...", color = MaterialTheme.colorScheme.primary, fontSize = TextUnit(20f, TextUnitType.Sp), modifier = Modifier.align(Alignment.Center))
    }
}

@Preview(showBackground = true)
@Composable
fun GreetingPreview() {
    MadeToRaceControllerTheme {
        Connecting()
    }
}